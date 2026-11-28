#include "app_settings.h"
#include "i18n.h"
#include <shlobj.h>
#include <cmath>
#include <vector>

// Portable storage: everything lives in settings.ini next to the exe (and data/ for the
// lock-screen helper), so a copy on any drive runs without touching the registry or
// %LOCALAPPDATA%. API keys are stored as plain text in the user's own file.
namespace {
const wchar_t* kSection = L"settings";

std::wstring ExeDir(){
    wchar_t p[MAX_PATH];
    if(!GetModuleFileNameW(nullptr,p,MAX_PATH))return L"";
    std::wstring d=p;
    size_t s=d.find_last_of(L"\\/");
    if(s==std::wstring::npos)return L"";
    d.resize(s);
    return d;
}
std::wstring IniPath(){
    std::wstring d=ExeDir();
    return d.empty()?L"settings.ini":d+L"\\settings.ini";
}
}
namespace settings {
DWORD Number(const wchar_t* n,DWORD fallback){
    wchar_t buf[64];
    DWORD sz=GetPrivateProfileStringW(kSection,n,nullptr,buf,64,IniPath().c_str());
    if(!sz)return fallback;
    wchar_t* end=nullptr;
    unsigned long v=wcstoul(buf,&end,10);
    if(end==buf)return fallback;
    return (DWORD)v;
}
std::wstring Text(const wchar_t* n,const wchar_t* fallback){
    std::vector<wchar_t> buf(1024,0);
    GetPrivateProfileStringW(kSection,n,fallback,buf.data(),(DWORD)buf.size(),IniPath().c_str());
    return buf.data();
}
bool PutNumber(const wchar_t* n,DWORD v){
    wchar_t b[16];
    swprintf(b,16,L"%lu",(unsigned long)v);
    return WritePrivateProfileStringW(kSection,n,b,IniPath().c_str())!=FALSE;
}
bool PutText(const wchar_t*n,const std::wstring&v){
    return WritePrivateProfileStringW(kSection,n,v.c_str(),IniPath().c_str())!=FALSE;
}
std::wstring DataDirectory(){std::wstring d=ExeDir();if(d.empty())return L"";d+=L"\\data";CreateDirectoryW(d.c_str(),nullptr);return d;}
bool Validate(const AppSettings&s,std::wstring&error){
    if(s.weatherSource<0||s.weatherSource>1){error=L"Выберите источник погоды.";return false;}
    if(s.batterySeconds<30||s.batterySeconds>3600){error=L"Интервал батареи должен быть от 30 секунд до 1 часа.";return false;}
    if(s.weatherMinutes<5||s.weatherMinutes>180){error=L"Интервал погоды должен быть от 5 минут до 3 часов.";return false;}
    if(s.lockscreenScale<50||s.lockscreenScale>200){error=L"Размер должен быть от 50 до 200%.";return false;}
    // A city is only required while the weather or air-quality widget is enabled.
    if(s.showWeather||s.showAir){
        if(s.city.empty()||s.city.size()>100||!std::isfinite(s.latitude)||!std::isfinite(s.longitude)||s.latitude< -90||s.latitude>90||s.longitude< -180||s.longitude>180){error=L"Выберите город или определите местоположение через Windows.";return false;}
    }
    for(const auto* value:{&s.accuweatherKey,&s.iqairKey}){if(value->size()>512||value->find_first_of(L"\r\n\t ")!=std::wstring::npos){error=L"В API-ключе есть пробелы или недопустимые символы.";return false;}}
    return true;
}
AppSettings Load(){AppSettings s;s.language=Text(L"Language",L"system");if(!i18n::Supported(s.language))s.language=L"system";s.weatherSource=(int)Number(L"WeatherSource",0);if(s.weatherSource>1)s.weatherSource=0;{int legacy=(int)Number(L"BatteryMinutes",0);s.batterySeconds=(int)Number(L"BatterySeconds",(DWORD)(legacy>=1?legacy*60:60));}s.weatherMinutes=(int)Number(L"WeatherMinutes",60);s.showDate=Number(L"ShowDate",0)!=0;s.locationFromSystem=Number(L"LocationFromSystem",0)!=0;s.showBattery=Number(L"ShowBattery",1)!=0;s.showWeather=Number(L"ShowWeather",0)!=0;s.showAir=Number(L"ShowAir",0)!=0;s.lockscreenEnabled=Number(L"LockscreenEnabled",0)!=0;s.lockscreenScale=(int)Number(L"LockscreenScale",55);s.taskbarColor=Number(L"TaskbarColor",CLR_INVALID);s.lockscreenColor=s.taskbarColor;s.city=Text(L"City");s.latitude=wcstod(Text(L"Latitude").c_str(),nullptr);s.longitude=wcstod(Text(L"Longitude").c_str(),nullptr);s.accuweatherKey=Text(L"AccuWeatherKey");s.iqairKey=Text(L"IQAirKey");s.lockscreenBackground=Text(L"LockscreenBackground");std::wstring error;if(!Validate(s,error)){s.batterySeconds=60;s.lockscreenScale=55;}return s;}
bool SaveLanguage(const std::wstring& language,std::wstring&error){if(!i18n::Supported(language)||!PutText(L"Language",language)){error=L"Не удалось сохранить язык.";return false;}return true;}
bool SaveDate(bool enabled,std::wstring&error){if(!PutNumber(L"ShowDate",enabled?1:0)){error=L"Не удалось сохранить отображение даты.";return false;}return true;}
bool SaveColors(COLORREF selected,std::wstring&error){if(selected!=CLR_INVALID&&(selected&0xFF000000u)){error=L"Недопустимый цвет.";return false;}if(!PutNumber(L"TaskbarColor",selected)||!PutNumber(L"LockscreenColor",selected)){error=L"Не удалось сохранить цвет.";return false;}return true;}
bool Save(const AppSettings&s,std::wstring&error){if(!Validate(s,error))return false;bool ok=true;auto n=[&](const wchar_t*k,DWORD v){ok=PutNumber(k,v)&&ok;};auto t=[&](const wchar_t*k,const std::wstring&v){ok=PutText(k,v)&&ok;};t(L"Language",s.language);n(L"WeatherSource",s.weatherSource);n(L"BatterySeconds",s.batterySeconds);n(L"WeatherMinutes",s.weatherMinutes);n(L"ShowDate",s.showDate);n(L"LocationFromSystem",s.locationFromSystem);n(L"ShowBattery",s.showBattery);n(L"ShowWeather",s.showWeather);n(L"ShowAir",s.showAir);n(L"LockscreenEnabled",s.lockscreenEnabled);n(L"LockscreenScale",s.lockscreenScale);n(L"TaskbarColor",s.taskbarColor);n(L"LockscreenColor",s.taskbarColor);t(L"City",s.city);t(L"Latitude",std::to_wstring(s.latitude));t(L"Longitude",std::to_wstring(s.longitude));t(L"AccuWeatherKey",s.accuweatherKey);t(L"IQAirKey",s.iqairKey);t(L"LockscreenBackground",s.lockscreenBackground);if(!ok)error=L"Не удалось сохранить настройки.";return ok;}
}
