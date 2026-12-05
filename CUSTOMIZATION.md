# 本仓库的定制内容 / Customizations in this repository

**基座项目 / Base project:** [unioneon/Wedgu](https://github.com/unioneon/Wedgu)（GPL-3.0-or-later），其上游为 krisgfx9/Wireless-Device-Battery-Monitor（原仓库已删除，Wedgu 分支为现存最完整继承者）。
**Base project:** [unioneon/Wedgu](https://github.com/unioneon/Wedgu) (GPL-3.0-or-later), whose upstream is krisgfx9/Wireless-Device-Battery-Monitor (the original repository has been deleted; the Wedgu fork is the most complete surviving continuation).

这是一个个人定制分支，面向"任务栏显示 2.4G 外设电量"的场景。
This is a personal fork focused on showing 2.4G peripheral battery levels in the Windows taskbar.

---

## 修改清单 / Changes vs upstream

**1. 设置存储便携化 / Portable settings storage**

中文：应用设置从 `HKCU\Software\WirelessBattery`（注册表）与 `%LOCALAPPDATA%\WirelessBattery` 改为 **exe 同目录 `settings.ini`**，锁屏助手缓存改为 exe 同目录 `data\`。整个程序可放在任意盘任意目录运行，运行期零注册表、零用户目录写入。
EN: Application settings moved from `HKCU\Software\WirelessBattery` (registry) and `%LOCALAPPDATA%\WirelessBattery` to a **`settings.ini` next to the exe**; the lock-screen helper cache now lives in `data\` beside the exe as well. The program runs from any folder on any drive with zero registry and zero user-profile writes at runtime.

**2. 修复启动时 i18n 不加载的问题 / Fix: UI language never loaded at startup**

中文：上游 `wWinMain` 未调用 `i18n::Configure()`，导致菜单始终显示源语言（俄语），只有打开过设置界面才会切换。现启动即按系统语言加载（简体中文系统下菜单为中文）。
EN: Upstream's `wWinMain` never called `i18n::Configure()`, so menus stayed in the source language (Russian) until the Settings dialog was opened. The catalog is now loaded at startup and follows the system language (Simplified Chinese systems get Chinese menus).

**3. 默认值调整 / Defaults**

中文：天气、空气质量、锁屏壁纸默认关闭（保持工具纯净、无网络请求）。
EN: Weather, air quality and lock-screen wallpaper widgets are disabled by default (lean, no network requests).

**4. 菜单字符串 i18n 化 / Menu strings through i18n**

中文：设备菜单/主菜单中若干硬编码俄文改为走翻译表（`i18n::T`）。
EN: Several hardcoded Russian strings in the device/main menus now go through the translation table (`i18n::T`).

**5. 清理 / Cleanup**

中文：移除上游 GitHub Actions 配置（个人分支不跑上游发布流水线）。
EN: Upstream GitHub Actions workflows removed (a personal fork does not run the upstream release pipeline).

**6. 任务栏只显示电量数字，按电量变色 / Number-only battery with level colours**

中文：设备图标默认隐藏（`ShowBatteryIcon=1` 可找回），每个设备只显示电量数字。数字颜色随电量变化：≥60% 绿、30–59% 橙、<30% 红、充电时蓝色；字体改为 Segoe UI Variable Text 半粗。自定义任务栏颜色不再覆盖电量色。
EN: Device icons are hidden by default (`ShowBatteryIcon=1` brings them back) and each device shows only its battery number. The colour follows the level: ≥60% green, 30–59% amber, <30% red, blue while charging; the font is now Segoe UI Variable Text Semibold. A custom taskbar colour no longer overrides the level colour.

**7. 天气与空气质量只在悬停提示里 / Weather and air quality live in the hover tooltip**

中文：天气、空气质量不再各占一个托盘图标，数据只出现在电量数字的悬停提示中：天气一行（温度、体感、湿度、风速），空气质量一行（AQI、等级、PM2.5），末尾一行数据来源。Windows 托盘提示上限 127 字符，放不下时自动省略 PM2.5 和来源行。网络数据到达时立即刷新提示，不必等下一次电量轮询。小组件（任务栏条）模式下空气质量图标仍保留在条上。
EN: Weather and air quality no longer take a tray icon of their own; both appear only in the battery tooltip: one weather line (temperature, feels-like, humidity, wind), one air-quality line (AQI, level, PM2.5) and a final data-credit line. A Windows tray tooltip holds at most 127 characters, so PM2.5 and the credit line are dropped first when it does not fit. Tooltips refresh as soon as the data arrives instead of waiting for the next battery poll. In strip mode the AQI face still sits on the strip.

**8. 免密钥空气质量 / Keyless air quality**

中文：未填写 IQAir key 时改用 Open-Meteo 空气质量接口（CAMS 全球模型：免注册、免 key，每小时数据，每 30 分钟刷新）。简体中文界面按国标 HJ 633-2012 由 PM2.5/PM10/SO2/NO2/O3/CO 浓度计算 AQI，并给出"优/良/轻度污染/…"等级；其他语言用接口自带的 US AQI。填写 IQAir key 则沿用 IQAir（每 15 分钟；中文界面取 aqicn）。注意：模型估算值与官方站点实测可能有出入。
EN: Without an IQAir key the level comes from Open-Meteo's Air Quality API (CAMS global model: no account, no key, hourly data, polled every 30 minutes). The Simplified-Chinese UI computes AQI from the PM2.5/PM10/SO2/NO2/O3/CO concentrations with China's HJ 633-2012 breakpoints and labels it 优/良/轻度污染/…; other languages use the API's US AQI. With an IQAir key IQAir is used as before (every 15 minutes; the Chinese UI reads aqicn). Model estimates can differ from station readings.

**9. 网络回退与刷新间隔 / Network fallback and intervals**

中文：网络请求先直连（WinHTTP 自动代理），仅当传输层失败（超时/连接被断）时重试一次 `127.0.0.1:10808`；应用从不修改系统代理设置。电量轮询间隔 `BatterySeconds`（30–3600 秒）与天气刷新间隔 `WeatherMinutes`（5–180 分钟）可在设置里调。
EN: Requests go direct first (WinHTTP automatic proxy) and retry once through `127.0.0.1:10808` only when the transport itself fails (timeout / closed connection); the app never changes system proxy settings. Battery polling (`BatterySeconds`, 30–3600 s) and weather refresh (`WeatherMinutes`, 5–180 min) are configurable.

**10. 简体中文覆盖 / Simplified-Chinese coverage**

中文：补齐漏翻译的字符串；城市搜索按人口降序，避免选到国外的同名城市。本分支新增的文案以英文为键并补中文翻译，其他语言回退为英文。
EN: Missing strings are translated; city search is sorted by population so a foreign namesake is not picked. New strings in this fork use English keys with a Chinese translation, so other languages fall back to English.

---

## 已验证的设备 / Verified devices

**雷蛇毒蝰 V3 Pro / Razer Viper V3 Pro**

中文：HyperPolling 接收器（1532:00C0/00C1），上游 Razer 驱动零改动直接可用，实测电量/充电/连接状态正确。鼠标休眠时显示"离线"，唤醒即恢复。
EN: HyperPolling dongle (1532:00C0/00C1). Works with zero code changes via the upstream Razer driver; battery, charging and connection state verified on hardware. A sleeping mouse reports "offline" and recovers on wake.

**iKF V11 Max（2.4G 接收器）/ iKF V11 Max (2.4G dongle)**

中文：**硬件不支持电量上报**。接收器为 C-Media CM002X1 方案（0D8C:0334）。经逆向官方 XearONE 程序确认：电池查询路径仅服务 CM108D 系芯片；官方程序将该 dongle 判定为 "Supported XearHID, but not CMedia's device"；官方界面亦无电量显示。**蓝牙模式**：Windows 会经 HFP 记录该耳机电量（本机留有上报记录），蓝牙连上电脑后托盘会显示对应数字——同一机制已在 OPPO Enco Air4 上实测；2.4G 接收器不上报属固件设计，非工具缺陷。若日后固件更新，参考下方"添加新设备"即可支持。
EN: **The hardware does not expose battery to the host.** The dongle is a C-Media CM002X1 design (0D8C:0334). Reverse-engineering the official XearONE app confirmed: the battery query path only targets CM108D-family chips; the app classifies this dongle as "Supported XearHID, but not CMedia's device"; the official UI shows no battery either. **Over Bluetooth** Windows records the headset's level through HFP (a report is present on this machine), so the tray shows a number for it while connected — the same mechanism was verified with an OPPO Enco Air4; the 2.4 GHz dongle not reporting is a firmware limitation, not a tool defect. If the firmware ever adds it, see "adding devices" below.

---

## 构建 / Build (MinGW-w64)

```
windres -i res\app.rc -o build\app_res.o --include-dir res
g++ -std=c++17 -Os -municode -mwindows -static -s -ffunction-sections -fdata-sections ^
    -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 src\*.cpp src\drivers\*.cpp build\app_res.o ^
    -o Wedgu.exe -lhid -lsetupapi -lcfgmgr32 -lole32 -loleaut32 -lcomctl32 -lgdi32 ^
    -lruntimeobject -lwinhttp -lcrypt32 -luuid -lshell32 -lshcore -lshlwapi -lgdiplus ^
    -lcomdlg32 -ldwmapi
```

中文：产物为约 1.7MB 的静态单文件 exe，无需任何运行库（详见 build.bat）。
EN: The result is a ~1.7MB static single-file exe with no runtime dependencies (see build.bat).

---

## 添加新设备 / Adding devices

中文：`Wedgu.exe --dump` 枚举所有 HID 集合；在 `src/drivers/` 仿照现有驱动（如 rongyuan.cpp 的查询式、misc_mice.cpp 的被动广播式）按 VID/PID 新增驱动文件并加入 build.bat 即可。
EN: `Wedgu.exe --dump` enumerates every HID collection. Add a driver file under `src/drivers/` matching by VID/PID (see rongyuan.cpp for query-style and misc_mice.cpp for passive-broadcast patterns) and add it to build.bat.

---

## 许可证 / License

中文：GPL-3.0-or-later（与上游一致）。本仓库的修改同样以 GPL-3.0-or-later 发布。
EN: GPL-3.0-or-later (same as upstream). The changes in this repository are likewise released under GPL-3.0-or-later.
