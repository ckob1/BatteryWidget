#pragma once
#include <windows.h>
#include <string>

struct AppSettings {
    std::wstring language=L"system";
    int batterySeconds=60;  // battery polling interval, 30..3600 s
    int weatherMinutes=60;  // weather refresh interval, 5..180 min
    int weatherSource=0; // 0 = Open-Meteo, 1 = optional AccuWeather
    bool showBattery=true,showWeather=false,showAir=false;
    bool showDate=false;
    bool locationFromSystem=false;
    bool lockscreenEnabled=false;
    int lockscreenScale=55;
    COLORREF taskbarColor=CLR_INVALID,lockscreenColor=CLR_INVALID;
    std::wstring city;
    double latitude=0,longitude=0;
    std::wstring accuweatherKey,iqairKey;
    std::wstring lockscreenBackground;
};
namespace settings {
AppSettings Load();
bool Save(const AppSettings& s,std::wstring& error);
// An immediate colour change must not save unrelated, unfinished form edits.
bool SaveColors(COLORREF selected,std::wstring& error);
bool SaveLanguage(const std::wstring&,std::wstring& error);
bool SaveDate(bool enabled,std::wstring& error);
bool Validate(const AppSettings& s,std::wstring& error);
std::wstring DataDirectory();
// Portable settings store: settings.ini next to the exe. Shared with main.cpp
// for per-device visibility and the widget/tray mode choice.
DWORD Number(const wchar_t* name,DWORD fallback);
std::wstring Text(const wchar_t* name,const wchar_t* fallback=L"");
bool PutNumber(const wchar_t* name,DWORD value);
bool PutText(const wchar_t* name,const std::wstring& value);
}
