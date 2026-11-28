# 本仓库的定制内容（相对上游 unioneon/Wedgu v1.1.2）

基座项目：[unioneon/Wedgu](https://github.com/unioneon/Wedgu)（GPL-3.0-or-later），其上游为
krisgfx9/Wireless-Device-Battery-Monitor（原仓库已删除，Wedgu 分支为现存最完整继承者）。

这是一个个人定制分支，面向"任务栏显示 2.4G 外设电量"的场景做了以下修改：

## 修改清单

1. **设置存储便携化**：应用设置从 `HKCU\Software\WirelessBattery`（注册表）与
   `%LOCALAPPDATA%\WirelessBattery` 改为 **exe 同目录 `settings.ini`**，锁屏助手缓存改为
   exe 同目录 `data\`。整个程序可放在任意盘任意目录运行，运行期零注册表、零用户目录写入。
2. **修复启动时 i18n 不加载的问题**：上游 `wWinMain` 未调用 `i18n::Configure()`，导致菜单
   始终显示源语言（俄语），只有打开过设置界面才会切换。现启动即按系统语言加载（简体中文系统
   下菜单为中文）。
3. **默认值调整**：天气、空气质量、锁屏壁纸默认关闭（保持工具纯净、无网络请求）。
4. **菜单字符串 i18n 化**：设备菜单/主菜单中若干硬编码俄文改为走翻译表（`i18n::T`）。

## 已验证的设备

- **雷蛇毒蝰 V3 Pro**（HyperPolling 接收器 1532:00C0/00C1）：上游 Razer 驱动零改动直接可用，
  实测电量/充电/连接状态正确。
- **iKF V11 Max**（2.4G 接收器，C-Media CM002X1 方案 0D8C:0334）：**硬件不支持电量上报**。
  经逆向官方 XearONE 程序确认（电池查询路径仅服务 CM108D 系芯片；官方程序将该 dongle 判定为
  "Supported XearHID, but not CMedia's device"；官方界面亦无电量显示）。蓝牙模式下也无标准
  GATT 电池服务。若日后固件更新，参考下方"添加新设备"即可支持。

## 构建（MinGW-w64）

```
g++ -std=c++17 -Os -municode -mwindows -static -s -ffunction-sections -fdata-sections ^
    -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 src\*.cpp src\drivers\*.cpp build\app_res.o ^
    -o Wedgu.exe -lhid -lsetupapi -lcfgmgr32 -lole32 -loleaut32 -lcomctl32 -lgdi32 ^
    -lruntimeobject -lwinhttp -lcrypt32 -luuid -lshell32 -lshcore -lshlwapi -lgdiplus ^
    -lcomdlg32 -ldwmapi
```

资源对象先用 `windres -i res\app.rc -o build\app_res.o --include-dir res` 生成（见 build.bat）。
产物为约 1.7MB 的静态单文件 exe，无需运行库。

## 添加新设备

`Wedgu.exe --dump` 枚举所有 HID 集合；在 `src/drivers/` 仿照现有驱动（如 rongyuan.cpp 的
查询式、misc_mice.cpp 的被动广播式）按 VID/PID 新增驱动文件并加入 build.bat 即可。

## 许可证

GPL-3.0-or-later（与上游一致）。本仓库的修改同样以 GPL-3.0-or-later 发布。
