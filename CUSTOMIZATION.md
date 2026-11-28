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

---

## 已验证的设备 / Verified devices

**雷蛇毒蝰 V3 Pro / Razer Viper V3 Pro**

中文：HyperPolling 接收器（1532:00C0/00C1），上游 Razer 驱动零改动直接可用，实测电量/充电/连接状态正确。鼠标休眠时显示"离线"，唤醒即恢复。
EN: HyperPolling dongle (1532:00C0/00C1). Works with zero code changes via the upstream Razer driver; battery, charging and connection state verified on hardware. A sleeping mouse reports "offline" and recovers on wake.

**iKF V11 Max（2.4G 接收器）/ iKF V11 Max (2.4G dongle)**

中文：**硬件不支持电量上报**。接收器为 C-Media CM002X1 方案（0D8C:0334）。经逆向官方 XearONE 程序确认：电池查询路径仅服务 CM108D 系芯片；官方程序将该 dongle 判定为 "Supported XearHID, but not CMedia's device"；官方界面亦无电量显示；蓝牙模式下也无标准 GATT 电池服务。属固件设计，非工具缺陷。若日后固件更新，参考下方"添加新设备"即可支持。
EN: **The hardware does not expose battery to the host.** The dongle is a C-Media CM002X1 design (0D8C:0334). Reverse-engineering the official XearONE app confirmed: the battery query path only targets CM108D-family chips; the app classifies this dongle as "Supported XearHID, but not CMedia's device"; the official UI shows no battery either; Bluetooth mode has no standard GATT battery service either. This is a firmware limitation, not a tool defect. If the firmware ever adds it, see "adding devices" below.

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
