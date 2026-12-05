#pragma once
#include "app_settings.h"
#include <string>
#include <cstdint>
#include <vector>

namespace environment {
struct Reading {
    bool valid=false, stale=false;
    int value=0, icon=0;
    int humidity=-1;        // %, weather only
    double windKmh=-1;      // km/h, weather only
    double apparentC=-999;  // feels-like °C, weather only
    int pm25=-1, pm10=-1;   // µg/m³, air quality only (-1 = not reported)
    std::wstring detail, observed;
    std::wstring category;  // air quality level as a source string for i18n::T()
    std::wstring credit;    // short data-source line for tooltips, e.g. "Open-Meteo (CC BY 4.0)"
};
struct Snapshot { Reading weather, air; };
struct Place {std::wstring name,detail;double latitude=0,longitude=0;};
bool ParseCities(const std::string&,std::vector<Place>&);
bool SearchCities(const std::wstring&,std::vector<Place>&,std::wstring& error);
// Parsing is independent of network and credentials so recorded responses can be tested safely.
// Air readings use China's HJ 633-2012 scale when chinaStandard is set, the US scale otherwise.
bool ParseAir(const std::string&,Reading&,bool chinaStandard);
bool ParseAirQuality(const std::string&,Reading&,bool chinaStandard);
bool ParseWeather(const std::string&,Reading&);
bool ParseOpenMeteo(const std::string&,Reading&);
int ChinaAqi(int pm25,int pm10,double so2,double no2,double o3,double coMg);
int AirIcon(int aqi,bool chinaStandard);
std::wstring AirCategory(int aqi,bool chinaStandard);
class Client {
    Snapshot data;
    uint64_t airDue=0,weatherDue=0;
    std::wstring airIdentity,weatherIdentity,location;
public:
    Snapshot Poll(const AppSettings&);
};
}
