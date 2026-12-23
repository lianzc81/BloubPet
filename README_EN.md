<div align="center">

<img src="docs/banner.png" alt="BloubPet desktop companion" width="100%">

# BloubPet

**A little companion for work, and a little ritual for clocking out.**

[![Windows x64](https://img.shields.io/badge/Windows-x64-4B83C3?style=flat-square)](https://github.com/lianzc81/BloubPet/releases)
![Native Win32](https://img.shields.io/badge/Native-Win32-6886A7?style=flat-square)
[![License: MIT](https://img.shields.io/badge/License-MIT-84A98C?style=flat-square)](LICENSE)

[**Download**](https://github.com/lianzc81/BloubPet/releases) · [Features](#features) · [Usage](#usage) · [简体中文](README.md)

</div>

BloubPet is a native Windows desktop pet adapted from [Bloub](https://github.com/jeremy-prt/bloub). It doesn't chase your cursor across the desktop. Instead, it watches with its eyes, reacts with expressions and keeps you company while you work.

The standalone executable requires no installation, browser, or separate runtime. It works offline except when you explicitly check for or download an update.

## Features

| Eye tracking | Interaction |
| :---: | :---: |
| <img src="docs/gaze.gif" width="280" alt="Eye tracking"> | <img src="docs/orbit.gif" width="280" alt="Orbit animation"> |
| Full-screen or proximity tracking | Automatic expressions and Orbit animation |

| Work countdown | Personalization |
| :---: | :---: |
| <img src="docs/countdown.gif" width="280" alt="Countdown"> | <img src="docs/gallery.png" width="280" alt="Shapes and colors"> |
| Set your work end time | 8 shapes, 12 colors, English and Simplified Chinese |

### Time to go!

At the end of your countdown, choose how Bloub should go home: metro, bicycle, car or rocket. Bloub hops aboard and rides off the desktop, or launches skyward.

<div align="center">
<img src="docs/departure.png" width="260" alt="Departure picker">
<img src="docs/departure.gif" width="500" alt="Four departure animations">
</div>

Selecting a transport exits the app after the animation. Choose **Stay here** to keep Bloub around. The preview option plays the animation and brings the pet back.

> GIFs show offline renders from the program rather than recorded Windows sessions. Departure is available from v0.1.5.

## Usage

1. Visit [Releases](https://github.com/lianzc81/BloubPet/releases).
2. Download **BloubPet.exe** for Windows x64 and run it. Alternatively, download the Windows x64 ZIP and extract the executable.
3. Exit any older version before starting a new one. Only one instance runs in a desktop session.

### Mouse gestures

| Gesture | Reaction |
| :--- | :--- |
| Click | Excited |
| Double-click | Confused |
| Triple-click | Orbit |
| Four clicks | Annoyed |
| Hold | Shy |
| Drag | Move |
| Fast approach | Scared |
| Right-click | Settings |

### Settings

Right-click Bloub to choose its size (75%, 100%, 125% or 150%), shape, color and language, select full-screen or nearby eye tracking, enable automatic expressions, configure the work countdown, play Catch the Glow, or toggle always-on-top.

The pet, countdown and departure dialog adapt to the current monitor DPI. The size setting allows additional adjustment.

Open **Work countdown** to show the timer, choose the hour and minute from 24-hour drop-down lists (default 18:00), or preview departure. Confirming a time starts the timer immediately; past times count down to the next day. The timer uses your local time.

Open **About → Check updates** to check GitHub Releases. Confirm a newer release to download its executable directly to your Downloads folder. File size and SHA-256 are checked. The app never replaces or launches the downloaded executable automatically.

Settings are stored locally in `%APPDATA%\BloubDesk\settings.ini`. The legacy directory name preserves compatibility with earlier versions.

## Build from source

BloubPet uses C and native Win32 layered windows with native-resolution antialiased vector silhouettes and a losslessly compressed 432px Orbit atlas. No Electron or browser runtime is required.

On Linux x86-64, install Node.js 24 along with the following dependencies:

```bash
sudo apt install gcc binutils python3 python3-pil fonts-noto-cjk liblz4-1 librsvg2-2 libcairo2 libglib2.0-0 file
git clone https://github.com/lianzc81/BloubPet.git
cd BloubPet
bash build.sh
```

The build generates the assets, runs logic tests, and creates a standalone Windows x64 `BloubPet.exe`.

## Credits

- Author: lianzc81 / dot
- Original [Bloub](https://github.com/jeremy-prt/bloub) by Jérémy Perret (MIT, based on commit `b4bb3c1`)
- Special thanks: 苗蛋

See [LICENSE](LICENSE) for the retained MIT license and copyright notice. This is not an official xAI project.

Report issues or suggest features in [GitHub Issues](https://github.com/lianzc81/BloubPet/issues). For display problems, include the application and Windows versions, screen resolution, and Windows display scaling.
