<div align="center">

<img src="docs/social-preview.png" alt="Wedgu — 在 Windows 时钟旁显示电量、天气和空气质量" width="100%">

[![Windows 10/11](https://img.shields.io/badge/Windows-10%20%2F%2011-0078D4)](https://github.com/unioneon/Wedgu/releases/tag/v1.1.2)
![13 languages](https://img.shields.io/badge/languages-13-64748B)
![Native C++](https://img.shields.io/badge/native-C%2B%2B17%20%2F%20Win32-334155)
[![GPL-3.0-or-later](https://img.shields.io/badge/license-GPL--3.0--or--later-2D8C5A)](LICENSE)

[English](README.md) · **简体中文**

</div>

> **本仓库是 Wedgu 的个人定制分支**：便携化设置（`settings.ini` 存在 exe 同目录——不写注册表、不写 %LOCALAPPDATA%）、修复 i18n 启动加载、默认简体中文界面、任务栏只显示电量数字并按电量变色、天气与免密钥空气质量只在悬停提示里显示，并已实测验证**雷蛇毒蝰 V3 Pro** 的电量读取。完整修改清单见 [CUSTOMIZATION.md](CUSTOMIZATION.md)。· [English](README.md) | **简体中文**

**Wedgu 把无线设备电量、天气、空气质量和日期放在 Windows 时钟旁的一小条区域里。**可以选择任务栏小组件或独立托盘图标，还能把同样的信息带到锁屏壁纸上。

这是一个小型原生 Windows 应用，轮廓图标、实时外观预览，界面支持 13 种语言。

## 一览

| 功能 | 说明 |
|---|---|
| **设备电量** | 鼠标、键盘、耳机、手柄的电量读数，轮询间隔 **1–60 分钟**可调。 |
| **天气** | **Open-Meteo 无需 API key**，每小时刷新。也可用你自己的 AccuWeather key（需对应套餐）。 |
| **空气质量** | **Open-Meteo 免密钥空气质量**（CAMS 模型估算）：简体中文界面按国标 HJ 633 计算 AQI，其他语言用美标，每 30 分钟刷新。填写 IQAir key 则改用站点数据，每 15 分钟刷新。 |
| **锁屏** | 可选锁屏壁纸小组件，**50–200% 大小调节**、实时预览，关闭时自动还原原壁纸。 |
| **外观** | 任务栏、托盘、锁屏共用一套颜色。六种预设、自定义 HEX 色和屏幕取色器。 |
| **位置与日期** | 搜索城市或使用 Windows 定位。可选系统日期，**DD.MM.YYYY** 格式，默认关闭。 |
| **语言** | **13 种语言**，自动跟随系统并即时切换。阿拉伯语含从右到左布局。 |

## 细看

<table>
<tr><td width="50%"><strong>你的小组件，你的配色</strong></td><td width="50%"><strong>锁屏实时预览</strong></td></tr>
<tr><td><img src="docs/screenshots/widgets.png" alt="Wedgu 小组件设置、轮询间隔与配色"></td><td><img src="docs/screenshots/lockscreen.png" alt="锁屏小组件预览与大小滑杆"></td></tr>
<tr><td>选择显示内容与电量刷新频率。</td><td>应用到壁纸前先调整大小。</td></tr>
</table>

<details>
<summary><strong>自定义配色、多语言与统一菜单</strong></summary>

<table>
<tr><td width="50%"><strong>个性化</strong></td><td width="50%"><strong>即时切换语言</strong></td></tr>
<tr><td><img src="docs/screenshots/colors.png" alt="锁屏预览中的自定义小组件颜色"></td><td><img src="docs/screenshots/about.png" alt="语言选择、作者与上游致谢"></td></tr>
</table>

<img src="docs/screenshots/menu.png" alt="Wedgu 统一右键菜单" width="360">

</details>

<p align="center"><img src="docs/screenshots/taskbar.png" alt="真实的任务栏小组件：鼠标键盘电量、天气、AQI 与日期" width="600"></p>

*真实应用截图。电量、天气、AQI 与日期反映截图时刻的数值。*

## 锁屏上的样子

![锁屏上的 Wedgu 小组件](docs/screenshots/lockscreen-live.png)

**解锁前就能看到要点。** 设备电量、天气、空气质量和系统日期整齐排在锁屏壁纸上。在设置中调整大小与颜色、实时预览，或彻底关闭锁屏显示。关闭后会还原原壁纸。

*真实 Windows 锁屏截图。读数反映截图时刻；顶部时钟与日期为 Windows 系统元素。*

## 快速开始（本分支）

1. 从源码构建：安装 [MinGW-w64](https://winlibs.com/)（含 g++ 与 windres），在仓库根目录运行 `build.bat`（或看下文"构建与测试"），得到约 1.7MB 的 `Wedgu.exe`。
2. 把 exe 放任意目录运行（**便携模式：全部设置存在 exe 同目录 `settings.ini`，不写注册表**）。
3. 右键点击任务栏小组件或托盘图标 → 菜单里可刷新、显示/隐藏设备、切换任务栏/托盘模式、开机自启。
4. 首次运行如遇 SmartScreen 提示，点"更多信息 → 仍要运行"（自编译未签名 exe 的正常现象）。

> 想用上游安装包？见下方的上游发布链接。本分支与上游二进制互不影响。

**换语言：** **设置 → 关于 → 应用语言**。默认跟随系统语言，不支持时回退英文。可选简体中文、英语、俄语、西语、法语、德语、阿拉伯语、葡语、日语、韩语、意语、土语、印地语。

## 本分支的修改（相对上游）

| 方面 | 修改 |
|---|---|
| **设置存储** | 从注册表与 %LOCALAPPDATA% 改为 **exe 同目录 `settings.ini`**，锁屏缓存改到 `data\`，运行期零 C 盘/注册表写入。 |
| **i18n 修复** | 上游启动时不加载语言目录，菜单固定俄语；现启动即按系统语言加载。 |
| **默认值** | 天气、空气质量、锁屏壁纸默认关闭。 |
| **菜单 i18n** | 若干硬编码俄文菜单串改走翻译表。 |
| **电量数字** | 任务栏/托盘只显示电量数字（设备图标可找回），按电量变色：≥60% 绿 / 30–59% 橙 / <30% 红 / 充电蓝。 |
| **悬停信息** | 天气（温度、体感、湿度、风）与空气质量（AQI、等级、PM2.5）只出现在电量数字的悬停提示里，不占任务栏位置。 |
| **免密钥空气质量** | Open-Meteo CAMS 模型，无需注册；简体中文界面按国标 HJ 633 计算 AQI。IQAir key 改为可选。 |
| **网络回退** | 直连失败时自动重试本机 `127.0.0.1:10808` 代理端口；从不修改系统代理设置。 |
| **刷新间隔** | 电量轮询 30 秒–1 小时、天气 5–180 分钟，均可在设置里调。 |
| **设备验证** | 毒蝰 V3 Pro 实测可用；iKF V11 Max 电量确认硬件不支持（详见 [CUSTOMIZATION.md](CUSTOMIZATION.md)）。 |

完整说明见 [CUSTOMIZATION.md](CUSTOMIZATION.md)，上游自身的变更见[变更日志](CHANGELOG.md)、[技术备注](LOCAL-CHANGES.md)与[存档的上游 README](UPSTREAM-README.md)。

## 硬件实测（含本分支新增）

| 设备 | 连接 | 验证行为 |
|---|---|---|
| **雷蛇毒蝰 V3 Pro** | HyperPolling 接收器 `1532:00C0` / `1532:00C1` | 本分支实测：电量、充电、连接状态正确；上游 Razer 驱动零改动。 |
| **iKF V11 Max** | 2.4G 接收器 `0D8C:0334`（C-Media CM002X1） | **固件不向主机上报电量**。逆向官方程序确认（其电池路径仅服务 CM108D 系芯片，且将该 dongle 判定为"非 C-Media 设备"）；无被动遥测。详见 [CUSTOMIZATION.md](CUSTOMIZATION.md)。 |
| **AJAZZ AK980 V2** | 2.4G 接收器 | 用户在测试版上确认电量读取。 |
| **Lofree Flow Lite84** | 2.4G 接收器 | 电量百分比、充电标志与电压；含应答与校验。 |
| **AJAZZ AK820 Pro** | 蓝牙 | Windows 电量读取、正确的键盘身份与去重。 |
| **WLMouse Beast X** | 1K 接收器 `36A7:A882` | 贡献者实测电量；接收器/线缆身份与充电状态有自动化测试覆盖。 |
| **罗技 MX Master 3S** | 罗技接收器 | 电量读取；漏报不会误标休眠。 |
| **索尼 WH-1000XM4** | 蓝牙 | 电量读取。 |
| **Xbox 无线手柄** | 蓝牙 | 电量显示与自定义手柄图标。 |

**AJAZZ 限制：** 实测的 `0C45:FDFD` 接收器不提供可用百分比；USB 直连显示 `USB` 标记而非虚构的 100%。该设备走蓝牙才有百分比；其他固件版本未验证。休眠的 Lofree 设备可能需要按键唤醒后刷新。

Windows 策略可能限制位置访问与锁屏壁纸更改。自定义 AQI 图标按 **0–50 / 51–70 / 71+**（国标为 **0–50 / 51–100 / 101+**）变化，仅为视觉提示，非官方健康分级。

Open-Meteo 免费公共接口仅限非商业用途；商业部署须遵循服务方条款。IQAir 与可选的 AccuWeather 取决于用户凭证、套餐与限额。天气与空气质量数据归属：**Open-Meteo / CAMS, CC BY 4.0**。城市搜索：**GeoNames / Open-Meteo**。

## 上游发布与隐私（供参考）

| 文件 | 用途 |
|---|---|
| `Wedgu-Setup-1.1.2.exe` | Windows x64 安装器，含开始菜单快捷方式与卸载器。支持按用户安装。 |
| `Wedgu-1.1.2-windows-x64-portable.zip` | 免安装便携版，解压即用。 |
| `Wedgu-1.1.2-source.zip` | 对应版本的应用源码、资源与构建说明。 |
| `headsetcontrol-4.3.0.tar.gz` | 内置耳机助手的对应源码。 |
| `SHA256SUMS.txt` | 发布资产的 SHA-256 校验。 |

将 `headsetcontrol.exe` 放在 `Wedgu.exe` 旁边即可支持更多 USB 耳机。天气与空气质量服务在取数时会收到所选城市；Windows 定位按需触发且需授权，不会持续追踪。壁纸备份与锁屏生成图保留在本地。SF Pro Display 字体仅在已安装时使用，**不分发任何 Apple 字体**。

## 需要支持你的设备？

上游作者提供付费适配（每台设备 $5，联系 [@mansdesigner on Telegram](https://t.me/mansdesigner)），适配结果会进入上游开源版本。**本分支用户**也可以按 [CUSTOMIZATION.md](CUSTOMIZATION.md) 的说明自行添加：`Wedgu.exe --dump` 枚举 HID 集合，在 `src/drivers/` 仿照现有驱动按 VID/PID 新增即可。

## 构建与测试

需要支持 C++17 的 MinGW-w64（`g++`、`windres`、`make`）：

```sh
make -j4
make test
node scripts/check-locales.js
```

PATH 里有 MinGW 时也可直接运行 `build.bat`。本分支的等价单命令与设备扩展流程见 [CUSTOMIZATION.md](CUSTOMIZATION.md)。打包需 Inno Setup 6/7：

```powershell
./installer/build-installer.ps1
```

打包脚本只生成本地文件、校验固定的 HeadsetControl 哈希，不会上传发布。设备与翻译改动见 [CONTRIBUTING.md](CONTRIBUTING.md)。

## 致谢与许可证

**[GPL-3.0-or-later](LICENSE)。** 原始应用：krisgfx9 与 Wireless Device Battery Monitor 贡献者。Wedgu 开发与品牌：[unioneon](https://github.com/unioneon/)。本分支的修改以相同许可证发布。

WLMouse 集成：[arsants](https://github.com/arsants)，移植自[上游驱动快照](https://github.com/notjiccu/wireless-device-battery-monitor/blob/79705baa15412ad1f96bd7c9d3798b5d981c0d2a/src/drivers/wlmouse.cpp)。Beast X 4K（`A887` / `A888`）使用不同协议，本驱动不支持；其余 WLMouse 型号未实测。

HeadsetControl：Sapd 与贡献者，GPL-3.0。JSON for Modern C++：Niels Lohmann 与贡献者，MIT。完整第三方声明见 [THIRD_PARTY_NOTICES.txt](installer/THIRD_PARTY_NOTICES.txt)。
