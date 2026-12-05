#include "environment.h"
#include "i18n.h"
#include "../vendor/json.hpp"
#include <winhttp.h>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <locale>

namespace {
using nlohmann::json;
std::wstring Wide(const std::string& s){if(s.empty())return {};int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),(int)s.size(),nullptr,0);if(!n)return {};std::wstring v(n,0);MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),v.data(),n);return v;}
struct Handle {HINTERNET p;~Handle(){if(p)WinHttpCloseHandle(p);}};
struct Response {DWORD status=0;std::string body;};
Response GetVia(const wchar_t* proxy,const wchar_t* host,const std::wstring& path,const std::wstring& bearer) {
    Response r;Handle session{proxy?WinHttpOpen(L"WirelessBattery/1.1-preview",WINHTTP_ACCESS_TYPE_NAMED_PROXY,proxy,WINHTTP_NO_PROXY_BYPASS,0)
                        :WinHttpOpen(L"WirelessBattery/1.1-preview",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0)};
    if(!session.p)return r;
    WinHttpSetTimeouts(session.p,4000,4000,6000,6000);
    Handle connection{WinHttpConnect(session.p,host,INTERNET_DEFAULT_HTTPS_PORT,0)};if(!connection.p)return r;
    Handle request{WinHttpOpenRequest(connection.p,L"GET",path.c_str(),nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE)};if(!request.p)return r;
    DWORD redirect=WINHTTP_OPTION_REDIRECT_POLICY_NEVER;WinHttpSetOption(request.p,WINHTTP_OPTION_REDIRECT_POLICY,&redirect,sizeof(redirect));
    std::wstring headers=L"Accept: application/json\r\n";if(!bearer.empty())headers+=L"Authorization: Bearer "+bearer+L"\r\n";
    if(!WinHttpSendRequest(request.p,headers.c_str(),(DWORD)headers.size(),WINHTTP_NO_REQUEST_DATA,0,0,0)||!WinHttpReceiveResponse(request.p,nullptr))return r;
    DWORD size=sizeof(r.status);WinHttpQueryHeaders(request.p,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&r.status,&size,nullptr);
    for(;;){DWORD available=0;if(!WinHttpQueryDataAvailable(request.p,&available)){r.status=0;break;}if(!available)break;if(r.body.size()+available>2*1024*1024){r.status=0;break;}size_t offset=r.body.size();r.body.resize(offset+available);DWORD read=0;if(!WinHttpReadData(request.p,r.body.data()+offset,available,&read)){r.status=0;break;}r.body.resize(offset+read);if(!read)break;}
    return r;
}
// Direct first; when the transport itself fails (timeout / connection closed, status 0)
// retry once through a local sing-box HTTP inbound, if one is listening.
Response Get(const wchar_t* host,const std::wstring& path,const std::wstring& bearer=L"") {
    Response r=GetVia(nullptr,host,path,bearer);
    if(r.status==0)r=GetVia(L"127.0.0.1:10808",host,path,bearer);
    return r;
}
std::wstring Encode(const std::wstring&s){int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0,nullptr,nullptr);std::string u(n,0);WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),u.data(),n,nullptr,nullptr);std::wstring out;const wchar_t* hex=L"0123456789ABCDEF";for(unsigned char c:u){if((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='.'||c=='_'||c=='~')out+=(wchar_t)c;else{out+=L'%';out+=hex[c>>4];out+=hex[c&15];}}return out;}
std::wstring Coordinates(const AppSettings&s){std::wostringstream out;out.imbue(std::locale::classic());out<<std::fixed<<std::setprecision(5)<<s.latitude<<L","<<s.longitude;return out.str();}
bool Date(const std::string&s){return s.size()>=19&&s[4]=='-'&&s[7]=='-'&&s[10]=='T'&&s[13]==':'&&s[16]==':';}
bool Old(const std::string&s,int hours){std::tm t{};std::istringstream in(s);in>>std::get_time(&t,"%Y-%m-%dT%H:%M:%S");if(in.fail())return true;auto seconds=_mkgmtime(&t);return seconds<0||std::time(nullptr)-seconds>hours*3600;}
void Failed(environment::Reading&r,DWORD status){r.stale=r.valid;r.detail=status==401||status==403?L"Проверьте API-ключ и тариф":status==429?L"Лимит запросов — повтор позже":status==200?L"Некорректный ответ сервиса":L"Нет связи с сервисом";}
}
namespace environment {
bool ParseCities(const std::string& body,std::vector<Place>& out){try{auto j=json::parse(body);std::vector<std::pair<int,Place>> places;if(!j.contains("results")){if(j.value("error",false))return false;out.clear();return true;}for(const auto& item:j.at("results")){Place p;p.name=Wide(item.at("name").get<std::string>());p.latitude=item.at("latitude").get<double>();p.longitude=item.at("longitude").get<double>();if(p.name.empty()||!std::isfinite(p.latitude)||!std::isfinite(p.longitude)||p.latitude< -90||p.latitude>90||p.longitude< -180||p.longitude>180)continue;p.detail=Wide(item.value("country",std::string{}));auto region=Wide(item.value("admin1",std::string{}));if(!region.empty()&&region!=p.name){if(!p.detail.empty())p.detail+=L" · ";p.detail+=region;}int population=0;if(item.contains("population")&&item.at("population").is_number())population=item.at("population").get<int>();places.push_back({population,std::move(p)});}std::stable_sort(places.begin(),places.end(),[](const auto&a,const auto&b){return a.first>b.first;});if(places.size()>6)places.resize(6);for(auto&[_,p]:places)out.push_back(std::move(p));return true;}catch(...){return false;}}
bool SearchCities(const std::wstring& query,std::vector<Place>& places,std::wstring& error){if(query.size()<2||query.size()>100){error=L"Введите название города (от 2 букв).";return false;}auto response=Get(L"geocoding-api.open-meteo.com",L"/v1/search?name="+Encode(query)+L"&count=6&language="+i18n::Code()+L"&format=json");if(response.status!=200||!ParseCities(response.body,places)){error=L"Не удалось найти город. Проверьте подключение и повторите.";return false;}if(places.empty()){error=L"Город не найден. Уточните название, например: Париж, Франция.";return false;}return true;}
// China's AQI (HJ 633-2012): the largest sub-index over the pollutants that have a reading.
// Table rows are {IAQI, PM2.5, PM10, SO2, NO2, O3 (1 h)} in µg/m³, plus CO in mg/m³.
int ChinaAqi(int pm25,int pm10,double so2,double no2,double o3,double coMg){
    struct Level{int iaqi;double pm25,pm10,so2,no2,o3,co;};
    static const Level table[]={{0,0,0,0,0,0,0},{50,35,50,50,40,160,2},{100,75,150,150,80,200,4},{150,115,250,475,180,300,14},{200,150,350,800,280,400,24},{300,250,420,1600,565,800,36},{400,350,500,2100,750,1000,48},{500,500,600,2620,940,1200,60}};
    const int count=(int)(sizeof(table)/sizeof(table[0]));
    auto sub=[&](double Level::* pollutant,double concentration){
        if(concentration<0)return 0;  // no reading for this pollutant
        int low=0;
        while(low+1<count&&concentration>=(table[low+1].*pollutant))++low;
        if(low+1==count)return 500;   // off the top of the table
        const Level& a=table[low];const Level& b=table[low+1];
        return (int)std::ceil(a.iaqi+(concentration-(a.*pollutant))*(b.iaqi-a.iaqi)/((b.*pollutant)-(a.*pollutant)));
    };
    int worst=sub(&Level::pm25,pm25);
    worst=(std::max)(worst,sub(&Level::pm10,pm10));
    worst=(std::max)(worst,sub(&Level::so2,so2));
    worst=(std::max)(worst,sub(&Level::no2,no2));
    worst=(std::max)(worst,sub(&Level::o3,o3));
    return (std::max)(worst,sub(&Level::co,coMg));
}
// Three faces: fine, acceptable, polluted. Both scales agree up to 50; China's "良" runs to 100.
int AirIcon(int aqi,bool chinaStandard){return aqi<=50?0:aqi<=(chinaStandard?100:70)?1:2;}
// Names are lookup keys (i18n::T); "Good" is already taken by a battery-level string, hence "Fine".
std::wstring AirCategory(int aqi,bool chinaStandard){
    static const wchar_t* china[]={L"Excellent",L"Fine",L"Lightly polluted",L"Moderately polluted",L"Heavily polluted",L"Severely polluted"};
    static const wchar_t* usa[]={L"Good",L"Moderate",L"Unhealthy for sensitive groups",L"Unhealthy",L"Very unhealthy",L"Hazardous"};
    int level=aqi<=50?0:aqi<=100?1:aqi<=150?2:aqi<=200?3:aqi<=300?4:5;
    return (chinaStandard?china:usa)[level];
}
bool ParseAir(const std::string&body,Reading&out,bool chinaStandard){try{auto j=json::parse(body);if(j.at("status")!="success")return false;auto p=j.at("data").at("current").at("pollution");
 // IQAir reports both scales; show the one the interface language expects.
 bool china=chinaStandard&&p.contains("aqicn")&&p.at("aqicn").is_number_integer();
 if(!(china?p.at("aqicn"):p.at("aqius")).is_number_integer())return false;
 int aqi=(china?p.at("aqicn"):p.at("aqius")).get<int>();auto ts=p.at("ts").get<std::string>();if(aqi<0||aqi>1000||!Date(ts))return false;Reading r;r.valid=true;r.value=aqi;r.icon=AirIcon(aqi,china);r.observed=Wide(ts);r.stale=Old(ts,4);r.category=AirCategory(aqi,china);r.credit=L"IQAir";r.detail=(china?std::wstring(L"AQI"):std::wstring(L"US AQI"))+L" · IQAir · "+Wide(j.at("data").at("city").get<std::string>());out=std::move(r);return true;}catch(...){return false;}}
// Open-Meteo Air Quality (CAMS model, no key): hourly concentrations in µg/m³ plus a ready-made US AQI.
bool ParseAirQuality(const std::string&body,Reading&out,bool chinaStandard){try{auto p=json::parse(body).at("current");auto ts=p.at("time").get<std::string>();if(ts.size()==16)ts+=":00";if(ts.empty()||ts.back()!='Z')ts+="Z";
 auto micrograms=[&](const char* key){try{double v=p.at(key).get<double>();return std::isfinite(v)&&v>=0&&v<50000?v:-1.0;}catch(...){return -1.0;}};
 Reading r;r.pm25=(int)std::lround(micrograms("pm2_5"));r.pm10=(int)std::lround(micrograms("pm10"));
 int aqi=-1;
 if(chinaStandard)aqi=ChinaAqi(r.pm25,r.pm10,micrograms("sulphur_dioxide"),micrograms("nitrogen_dioxide"),micrograms("ozone"),micrograms("carbon_monoxide")/1000.0);
 else try{int v=p.at("us_aqi").get<int>();if(v>=0&&v<=1000)aqi=v;}catch(...){}
 if(aqi<0||!Date(ts))return false;
 r.valid=true;r.value=aqi;r.icon=AirIcon(aqi,chinaStandard);r.observed=Wide(ts);r.stale=Old(ts,4);r.category=AirCategory(aqi,chinaStandard);r.credit=L"Open-Meteo (CC BY 4.0)";
 r.detail=r.category+(r.pm25>=0?L" · PM2.5 "+std::to_wstring(r.pm25):L"")+(r.pm10>=0?L" · PM10 "+std::to_wstring(r.pm10):L"")+L" · CAMS · "+r.credit;
 out=std::move(r);return true;}catch(...){return false;}}
bool ParseWeather(const std::string&body,Reading&out){try{auto j=json::parse(body);auto p=j.at(0);double temp=p.at("Temperature").at("Metric").at("Value").get<double>();int icon=p.at("WeatherIcon").get<int>();auto ts=p.at("LocalObservationDateTime").get<std::string>();if(!std::isfinite(temp)||temp< -100||temp>70||icon<1||icon>44||!Date(ts))return false;Reading r;r.valid=true;r.value=(int)std::round(temp);r.icon=icon;r.observed=Wide(ts);auto epoch=p.at("EpochTime").get<int64_t>();r.stale=std::time(nullptr)-epoch>4*3600;r.credit=L"AccuWeather";r.detail=Wide(p.at("WeatherText").get<std::string>())+L" · AccuWeather";out=std::move(r);return true;}catch(...){return false;}}
bool ParseOpenMeteo(const std::string&body,Reading&out){try{auto p=json::parse(body).at("current");double temp=p.at("temperature_2m").get<double>();int code=p.at("weather_code").get<int>();int day=p.at("is_day").get<int>();auto ts=p.at("time").get<std::string>();if(ts.size()==16)ts+=":00";if(!std::isfinite(temp)||temp< -100||temp>70||!Date(ts)||(day!=0&&day!=1))return false;
 int icon=0;std::wstring name;
 switch(code){case 0:icon=day?1:33;name=L"Ясно";break;case 1:case 2:icon=day?3:35;name=L"Переменная облачность";break;case 3:icon=7;name=L"Облачно";break;case 45:case 48:icon=11;name=L"Туман";break;case 51:case 53:case 55:icon=12;name=L"Морось";break;case 56:case 57:case 66:case 67:icon=26;name=L"Ледяной дождь";break;case 61:case 63:case 65:icon=18;name=L"Дождь";break;case 71:case 73:case 75:case 77:icon=22;name=L"Снег";break;case 80:case 81:case 82:icon=12;name=L"Ливень";break;case 85:case 86:icon=23;name=L"Снежный ливень";break;case 95:case 96:case 99:icon=15;name=L"Гроза";break;default:return false;}
 Reading r;r.valid=true;r.value=(int)std::round(temp);r.icon=icon;r.observed=Wide(ts+"Z");r.stale=Old(ts,4);r.credit=L"Open-Meteo (CC BY 4.0)";r.detail=name+L" · Open-Meteo (CC BY 4.0)";try{r.apparentC=p.at("apparent_temperature").get<double>();if(r.apparentC< -100||r.apparentC>70)r.apparentC=-999;}catch(...){r.apparentC=-999;}try{r.humidity=p.at("relative_humidity_2m").get<int>();if(r.humidity<0||r.humidity>100)r.humidity=-1;}catch(...){r.humidity=-1;}try{r.windKmh=p.at("wind_speed_10m").get<double>();if(r.windKmh<0||r.windKmh>200)r.windKmh=-1;}catch(...){r.windKmh=-1;}out=std::move(r);return true;}catch(...){return false;}}
Snapshot Client::Poll(const AppSettings&s){
    uint64_t now=GetTickCount64();auto coords=Coordinates(s);
    // Credentials are kept only in memory here; never written to caches, logs, URLs in errors.
    bool china=i18n::Code()==L"zh-CN";  // Simplified Chinese expects China's AQI scale (HJ 633)
    auto ai=s.iqairKey+coords+(china?L"cn":L"us"),wi=std::to_wstring(s.weatherSource)+s.accuweatherKey+coords+i18n::Code();
    if(ai!=airIdentity){airIdentity=ai;airDue=0;data.air={};}if(wi!=weatherIdentity){weatherIdentity=wi;weatherDue=0;location.clear();data.weather={};}
    if(s.showAir&&now>=airDue){
        // Without an IQAir key the level comes from Open-Meteo's CAMS model: no registration, hourly
        // data, so it is polled every 30 minutes. IQAir adds station readings every 15 minutes.
        bool keyless=s.iqairKey.empty();airDue=now+(keyless?30:15)*60*1000;auto comma=coords.find(L',');
        auto r=keyless?Get(L"air-quality-api.open-meteo.com",L"/v1/air-quality?latitude="+coords.substr(0,comma)+L"&longitude="+coords.substr(comma+1)+L"&current=us_aqi,pm10,pm2_5,carbon_monoxide,nitrogen_dioxide,sulphur_dioxide,ozone&timezone=GMT&forecast_days=1")
                      :Get(L"api.airvisual.com",L"/v2/nearest_city?lat="+coords.substr(0,comma)+L"&lon="+coords.substr(comma+1)+L"&key="+Encode(s.iqairKey));
        if(r.status!=200||!(keyless?ParseAirQuality(r.body,data.air,china):ParseAir(r.body,data.air,china)))Failed(data.air,r.status);
        if(r.status==429||r.status==401||r.status==403)airDue=now+60*60*1000;
    }
    if(s.weatherSource==0){if(s.showWeather&&now>=weatherDue){weatherDue=now+(DWORD)s.weatherMinutes*60*1000;auto comma=coords.find(L',');auto r=Get(L"api.open-meteo.com",L"/v1/forecast?latitude="+coords.substr(0,comma)+L"&longitude="+coords.substr(comma+1)+L"&current=temperature_2m,weather_code,is_day,apparent_temperature,relative_humidity_2m,wind_speed_10m&timezone=GMT&forecast_days=1");if(r.status!=200||!ParseOpenMeteo(r.body,data.weather))Failed(data.weather,r.status);}}
    else if(s.accuweatherKey.empty()){data.weather={};data.weather.detail=L"Добавьте API-ключ AccuWeather в настройках";}
    else if(s.showWeather&&now>=weatherDue){weatherDue=now+(DWORD)s.weatherMinutes*60*1000;DWORD status=200;
        if(location.empty()){auto r=Get(L"dataservice.accuweather.com",L"/locations/v1/cities/geoposition/search?q="+Encode(coords)+L"&language="+i18n::Code(),s.accuweatherKey);status=r.status;if(status==200)try{location=Wide(json::parse(r.body).at("Key").get<std::string>());}catch(...){status=0;}}
        if(!location.empty()){auto r=Get(L"dataservice.accuweather.com",L"/currentconditions/v1/"+Encode(location)+L"?language="+i18n::Code(),s.accuweatherKey);status=r.status;if(status!=200||!ParseWeather(r.body,data.weather))Failed(data.weather,status);}else Failed(data.weather,status);
    }
    // Re-evaluate age even when polling is paused or data is cached.
    if(data.air.valid&&Old(std::string(data.air.observed.begin(),data.air.observed.end()),4))data.air.stale=true;
    return data;
}
}
