<div align="center">

<img src="docs/social-preview.png" alt="Wedgu — batteries, weather and air quality beside your Windows clock" width="100%">

[![Windows 10/11](https://img.shields.io/badge/Windows-10%20%2F%2011-0078D4)](https://github.com/unioneon/Wedgu/releases/tag/v1.1.2)
![13 languages](https://img.shields.io/badge/languages-13-64748B)
![Native C++](https://img.shields.io/badge/native-C%2B%2B17%20%2F%20Win32-334155)
[![GPL-3.0-or-later](https://img.shields.io/badge/license-GPL--3.0--or--later-2D8C5A)](LICENSE)

[**Download installer**](https://github.com/unioneon/Wedgu/releases/download/v1.1.2/Wedgu-Setup-1.1.2.exe) · [**Portable ZIP**](https://github.com/unioneon/Wedgu/releases/download/v1.1.2/Wedgu-1.1.2-windows-x64-portable.zip) · [Release notes](https://github.com/unioneon/Wedgu/releases/tag/v1.1.2) · [Русский](docs/README.ru.md) · **English** · [简体中文](README.zh-CN.md)

</div>

> **This is a personal fork of Wedgu** with portable settings (`settings.ini` next to the exe — no registry, no `%LOCALAPPDATA%`), an i18n startup fix, Simplified-Chinese UI defaults, number-only battery icons with level colours, weather and keyless air quality in the hover tooltip, and on-hardware verification for the **Razer Viper V3 Pro**. The full change list is in [CUSTOMIZATION.md](CUSTOMIZATION.md). Build from source with `build.bat` / `make`; upstream release binaries are unaffected. · **English** | [简体中文](README.zh-CN.md)

**Wedgu puts wireless device batteries, weather, air quality and the date in a compact row beside your Windows clock.** Choose the taskbar or individual tray icons, then bring the same information to your lock-screen wallpaper.

Built as a small native Windows application, with outline icons, a live appearance preview and settings in 13 languages.

## At a glance

| Feature | What you get |
|---|---|
| **Device batteries** | Mouse, keyboard, headset and controller readings, with battery polling adjustable from **1 to 60 minutes**. |
| **Weather** | **Open-Meteo without an API key**, refreshed hourly. Optional AccuWeather support with your own key and eligible plan. |
| **Air quality** | **Open-Meteo air quality without a key** (CAMS model): China's HJ 633 AQI in the Simplified-Chinese UI, US AQI elsewhere, refreshed every 30 minutes. Add an IQAir key for station readings every 15 minutes. |
| **Lock screen** | Optional wallpaper widgets, **50–200% size control**, live preview and restoration of the original background when disabled. |
| **Appearance** | One shared color for taskbar, tray and lock screen. Six presets, custom HEX colors and a screen eyedropper. |
| **Location & date** | Search for a city or detect your location through Windows. Optional system date in **DD.MM.YYYY** format, off by default. |
| **Languages** | **13 languages**, automatic system-language selection and instant switching. Arabic includes right-to-left layout. |

## A closer look

<table>
<tr><td width="50%"><strong>Your widgets, your colors</strong></td><td width="50%"><strong>A live lock-screen preview</strong></td></tr>
<tr><td><img src="docs/screenshots/widgets.png" alt="Wedgu widget settings, polling interval and color presets"></td><td><img src="docs/screenshots/lockscreen.png" alt="Lock-screen widget preview and size slider"></td></tr>
<tr><td>Choose what appears and how often batteries update.</td><td>Adjust the size before applying it to your wallpaper.</td></tr>
</table>

<details>
<summary><strong>Custom colors, languages and the unified menu</strong></summary>

<table>
<tr><td width="50%"><strong>Make it yours</strong></td><td width="50%"><strong>Switch languages instantly</strong></td></tr>
<tr><td><img src="docs/screenshots/colors.png" alt="Custom widget color in the lock-screen preview"></td><td><img src="docs/screenshots/about.png" alt="Language selection, author and upstream attribution"></td></tr>
</table>

<img src="docs/screenshots/menu.png" alt="Wedgu unified context menu" width="360">

</details>

<p align="center"><img src="docs/screenshots/taskbar.png" alt="Real taskbar widgets showing mouse and keyboard batteries, weather, AQI and date" width="600"></p>

*Actual application screenshots. Battery levels, weather, AQI and date reflect the time of capture.*

## On your lock screen

![Wedgu widgets on the Windows lock screen](docs/screenshots/lockscreen-live.png)

**Your essentials, before you unlock.** Device battery levels, weather, air quality and the system date sit in a clean, compact row on your lock-screen wallpaper. Adjust the widget size and color in Settings, preview the result, or switch lock-screen display off entirely. Disabling it restores the original background.

*Real Windows lock-screen screenshot. Readings reflect the time of capture; the clock and date at the top are Windows system elements.*

## Get started

1. Download the [installer](https://github.com/unioneon/Wedgu/releases/download/v1.1.2/Wedgu-Setup-1.1.2.exe), or extract the complete [portable ZIP](https://github.com/unioneon/Wedgu/releases/download/v1.1.2/Wedgu-1.1.2-windows-x64-portable.zip) and run `Wedgu.exe`.
2. Right-click a widget or tray icon and open **Settings**. In **City & services**, search for your city or choose Windows location.
3. Open-Meteo weather **and air quality** work without a key. Optionally add your own [IQAir API key](https://dashboard.iqair.com/personal/api-keys) for station-based readings.
4. Choose the widgets, color and battery interval you want. Enable lock-screen display if desired, then click **Apply**.

**Auto color:** system foreground on the taskbar/tray, white on the lock screen. A custom color applies to all three. Date and color changes take effect immediately; other settings use Apply.

**Change language:** **Settings → About → App language**. The default follows the system UI language, falling back to English when unsupported. Choose English, Russian, Spanish, Simplified Chinese, French, German, Arabic, Portuguese, Japanese, Korean, Italian, Turkish or Hindi.

## Downloads and privacy

| File | Purpose |
|---|---|
| `Wedgu-Setup-1.1.2.exe` | Windows x64 installer, Start menu shortcut and uninstaller. Per-user installation is supported. |
| `Wedgu-1.1.2-windows-x64-portable.zip` | Run without installation; extract the entire archive. |
| `Wedgu-1.1.2-source.zip` | Matching application source, resources and build instructions. |
| `headsetcontrol-4.3.0.tar.gz` | Corresponding source for the bundled headset helper. |
| `SHA256SUMS.txt` | SHA-256 checksums for the release assets. |

Keep `headsetcontrol.exe` beside `Wedgu.exe` for supported USB headsets. Portable stores preferences in the Windows user profile and shares them with an installed copy. API keys are protected with **Windows DPAPI**; personal keys and settings are not included in distributions. The legacy `WirelessBattery` registry/data directory names are retained for migration.

Weather and air-quality providers receive the selected location when fetching data. Windows location detection is on demand and requires permission; it does not continuously track your location. Wallpaper backup and generated lock-screen images remain local in `%LOCALAPPDATA%\WirelessBattery`.

SF Pro Display is used when already installed. **No Apple font is redistributed.** Windows fonts provide fallback and additional script coverage.

## What changed from the original?

Wedgu is an independent fork of **[Wireless Device Battery Monitor](https://github.com/krisgfx9/Wireless-Device-Battery-Monitor)** by **[krisgfx9](https://github.com/krisgfx9)**, based on **[v1.0.4](https://github.com/krisgfx9/Wireless-Device-Battery-Monitor/releases/tag/v1.0.4)**. Its native Win32 architecture, original device support and much of the driver code come from upstream. This is a separate project release.

| Area | Changes in this fork |
|---|---|
| **Widgets & services** | Open-Meteo weather, optional IQAir/AccuWeather, system date and lock-screen wallpaper widgets. |
| **Settings** | Redesigned UI, adjustable polling and lock-screen size, shared color picker, city search, Windows location, 13 languages and About page. |
| **Visuals** | Wedgu branding, smooth outline device/weather/AQI icons, DPI-aware rendering and a custom gamepad icon. |
| **Mouse status** | A missed battery response no longer falsely marks an active mouse asleep. Cached readings are explicitly labeled. |
| **Keyboards** | Lofree Flow Lite84 receiver protocol support; AJAZZ AK820 Pro identification, USB marker handling, Bluetooth normalization and cross-transport deduplication. |
| **Quality & packaging** | Tests for translations, settings, rendering, provider responses and device protocols; installer, portable, matching sources and checksums. |

See the [changelog](CHANGELOG.md), [technical notes](LOCAL-CHANGES.md) and [archived upstream README](UPSTREAM-README.md).

## Hardware verification

AK980 support includes the known 33-byte SONiX receiver protocol and a separate 65-byte vendor-info protocol for newer revisions. AK980 V2 over 2.4 GHz is user-confirmed; the newer protocol and USB paths are covered by automated tests but have not been hardware-confirmed in this project.

| Device | Connection | Verified behavior |
|---|---|---|
| **Razer Viper V3 Pro** | HyperPolling dongle `1532:00C0` / `1532:00C1` | Battery, charging and connection state verified by this fork on hardware; works via the stock Razer driver with no code changes. |
| **iKF V11 Max** | 2.4 GHz dongle `0D8C:0334` (C-Media CM002X1) | **Battery is not exposed to the host by the firmware.** Confirmed by reverse-engineering the official vendor app (its battery path only targets CM108D-family chips and it flags this dongle "not CMedia's device"); no passive telemetry either. Documented in [CUSTOMIZATION.md](CUSTOMIZATION.md). |
| **AJAZZ AK980 V2** | 2.4 GHz receiver | Battery reading confirmed by a user on the test build. |
| **Lofree Flow Lite84** | 2.4 GHz receiver | Battery percentage, charging flag and voltage; response and checksum validation. |
| **AJAZZ AK820 Pro** | Bluetooth | Windows battery reading, correct keyboard identity and duplicate suppression. |
| **WLMouse Beast X** | 1K receiver `36A7:A882` | Battery reading reported working by the contributor; receiver/cable identity and charging are covered by automated tests. |
| **Logitech MX Master 3S** | Logitech receiver | Battery reading; missed polls do not invent sleep. |
| **Sony WH-1000XM4** | Bluetooth | Battery reading. |
| **Xbox Wireless Controller** | Bluetooth | Battery display and the custom controller icon. |

**AJAZZ limitation:** the tested `0C45:FDFD` receiver does not supply a usable numeric percentage. The tested USB unit returns an `FF` marker, displayed as `USB`, not an invented 100%. Use Bluetooth for a percentage on that unit; other firmware revisions are unverified. Sleeping Lofree devices may need a keypress and refresh.

Windows policies may restrict location access and lock-screen wallpaper changes. The custom AQI icons change at **0–50 / 51–70 / 71+** (**0–50 / 51–100 / 101+** on China's scale); these are visual cues, not official health categories.

Open-Meteo's free public endpoint is intended for non-commercial use. Commercial deployments must follow the provider's current terms and use a suitable plan. IQAir and optional AccuWeather access depend on the user's credentials, plan and provider limits. Weather and air-quality attribution: **Open-Meteo / CAMS, CC BY 4.0**. City search: **GeoNames / Open-Meteo**.

## Need support for your device?

**Custom device support — $5 per device.** If your mouse, keyboard, headset or controller is missing, I can add support for it. Message [@mansdesigner on Telegram](https://t.me/mansdesigner) with the exact model and connection type to discuss the integration.

The resulting device support will be included in the **public, open-source version of Wedgu**, so everyone with the same device can benefit from it.

## Build and test

Use MinGW-w64 with C++17 support (`g++`, `windres`, `make`):

```sh
make -j4
make test
node scripts/check-locales.js
```

`build.bat` is also available with MinGW on PATH. Packaging requires Inno Setup 6/7:

```powershell
./installer/build-installer.ps1
```

The packaging script produces local files, verifies the pinned HeadsetControl hashes and never uploads a release. See [CONTRIBUTING.md](CONTRIBUTING.md) for device and translation changes.

## Credits and license

**[GPL-3.0-or-later](LICENSE).** Original application: krisgfx9 and the Wireless Device Battery Monitor contributors. Wedgu development and branding: [unioneon](https://github.com/unioneon/).

WLMouse integration: [arsants](https://github.com/arsants), ported from [the upstream driver snapshot](https://github.com/notjiccu/wireless-device-battery-monitor/blob/79705baa15412ad1f96bd7c9d3798b5d981c0d2a/src/drivers/wlmouse.cpp). Original Beast X 4K (`A887` / `A888`) uses a different protocol and is not supported by this driver. Other listed WLMouse variants have not been verified on hardware here.

HeadsetControl: Sapd and contributors, GPL-3.0. JSON for Modern C++: Niels Lohmann and contributors, MIT. Complete notices and data attribution are in [THIRD_PARTY_NOTICES.txt](installer/THIRD_PARTY_NOTICES.txt).
