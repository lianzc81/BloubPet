<div align="center">

<img src="docs/banner-plush.png" alt="BloubPet desktop companion" width="100%">

# BloubPet

**A little companion for work, and a little ritual for clocking out.**

[![Windows x64](https://img.shields.io/badge/Windows-x64-4B83C3?style=flat-square)](https://github.com/lianzc81/BloubPet/releases)
[![Releases](https://img.shields.io/github/v/release/lianzc81/BloubPet?style=flat-square&label=Release)](https://github.com/lianzc81/BloubPet/releases)
![Native Win32](https://img.shields.io/badge/Native-Win32-6886A7?style=flat-square)
[![License: MIT](https://img.shields.io/badge/License-MIT-84A98C?style=flat-square)](LICENSE)

[**Download EXE**](https://github.com/lianzc81/BloubPet/releases/latest/download/BloubPet.exe) · [Releases](https://github.com/lianzc81/BloubPet/releases) · [Features](#features) · [Usage](#usage) · [简体中文](README.md)

</div>

BloubPet is a native Windows desktop pet adapted from [Bloub](https://github.com/jeremy-prt/bloub). It doesn't chase your cursor across the desktop. Instead, it watches with its eyes, reacts with expressions and keeps you company while you work.

The standalone executable requires no installation, browser, or separate runtime. It works offline except when you explicitly check for or download an update.

## What's new in v0.1.9

- **Nearby tracking by default:** on first launch, the pet follows the cursor only when it is nearby. Previously saved tracking preferences are preserved.

### v0.1.8 highlights

- **Plush style:** switch between classic and textured looks for all eight shapes and twelve colors.
- **Refined edges:** supersampling and alpha-aware feathering reduce jaggies and stray pixels on light backgrounds.
- **Organized menus:** list-style settings are grouped above independent toggles; the About dialog keeps only the project's repository link.

## Features

| Eye tracking | Interaction |
| :---: | :---: |
| <img src="docs/gaze.gif" width="280" alt="Eye tracking"> | <img src="docs/orbit.gif" width="280" alt="Orbit animation"> |
| Full-screen or proximity tracking | Automatic expressions and Orbit animation |

| Work countdown | Personalization |
| :---: | :---: |
| <img src="docs/countdown.gif" width="280" alt="Countdown"> | <img src="docs/gallery.png" width="280" alt="Shapes and colors"> |
| Set your work end time | 8 shapes, 12 colors, English and Simplified Chinese |

### Plush style

Toggle **Plush style** in the context menu to switch between the classic and textured looks. All eight shapes and twelve colors are supported, with the same eye tracking, expressions, shape morphs, and departure interaction. The [MIT-licensed MeowSora PlushBot textures](assets/plush/NOTICE.md) are baked into the native renderer; no browser runtime is required. Supersampling and alpha-aware edge feathering keep the fur natural on light backgrounds.

<div align="center">
<img src="docs/plush-preview.png" width="780" alt="Eight shapes in classic and plush styles">
</div>

<details>
<summary>View refined fur edges on a white background</summary>

<img src="docs/plush-edge.png" width="780" alt="Before and after edge detail on a white background">

</details>

### Time to go!

At the end of your countdown, a compact popup anchored to Bloub invites you to choose how to go home: metro, bicycle, car or rocket. Bloub crouches, hops aboard and settles into its seat. The bike and car wheels turn as they accelerate, while the rocket ignites and launches skyward.

| Compact departure picker | Anchored to the pet |
| :---: | :---: |
| <img src="docs/departure.png" width="220" alt="Four transport choices"> | <img src="docs/departure-anchored.png" width="460" alt="Popup above Bloub with screen edge avoidance"> |

<div align="center">
<img src="docs/departure.gif" width="780" alt="Four departure animations playing together">
</div>

Selecting a transport exits the app after the animation. Choose **Stay here** to keep Bloub around. The preview option plays the animation and brings the pet back.

> Previews are offline renders from the program rather than recorded Windows sessions. All four departure animations and the anchored picker remain available.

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

Right-click Bloub to choose its size (75%, 100%, 125% or 150%), shape, color, language, eye tracking and countdown from the submenu group. Below the game action are three independent toggles: Plush style, Auto moods and Always on top.

New installations default to nearby eye tracking; previously saved choices are preserved. The pet, countdown and departure dialog adapt to the current monitor DPI. The size setting allows additional adjustment.

Open **Work countdown** to show the timer, choose the hour and minute from 24-hour drop-down lists (default 18:00), or preview departure. Confirming a time starts the timer immediately; past times count down to the next day. The timer uses your local time.

Open **About → Check updates** to check GitHub Releases. Confirm a newer release to download its executable directly to your Downloads folder. File size and SHA-256 are checked. The app never replaces or launches the downloaded executable automatically.

Settings are stored locally in `%APPDATA%\BloubDesk\settings.ini`. The legacy directory name preserves compatibility with earlier versions.

## Build from source

BloubPet uses C and native Win32 layered windows with native-resolution antialiased vector silhouettes and a losslessly compressed 432px Orbit atlas. No Electron or browser runtime is required.

On Linux x86-64, install Node.js 24 along with the following dependencies:

```bash
sudo apt install gcc binutils python3 python3-pil python3-numpy fonts-noto-cjk liblz4-1 librsvg2-2 libcairo2 libglib2.0-0 file
git clone https://github.com/lianzc81/BloubPet.git
cd BloubPet
bash build.sh
```

The build generates intermediate assets under `build/`, runs regression tests, and creates a standalone Windows x64 `BloubPet.exe` in the repository root.

### Repository layout

```text
src/       Native Win32 renderer, interaction, and animation engine
assets/    Icon, plush textures, and licenses
tools/     Asset generation, linking, and banner tools
tests/     Rendering, countdown, menu, and regression tests
docs/      Feature previews, GIFs, and documentation
build.sh   One-command build entry point
```

Generated files in `build/` are not tracked. Run `bash build.sh --reuse-assets --banner` to regenerate the README banner from the native renderer.

## Credits

- Author: lianzc81 / dot
- Original [Bloub](https://github.com/jeremy-prt/bloub) by Jérémy Perret (MIT, based on commit `b4bb3c1`)
- Plush textures: [MeowSora / Synthetify Labs](assets/plush/NOTICE.md) (MIT)
- Special thanks: 苗蛋

See [LICENSE](LICENSE) for the retained MIT license and copyright notice. This is not an official xAI project.

Report issues or suggest features in [GitHub Issues](https://github.com/lianzc81/BloubPet/issues). For display problems, include the application and Windows versions, screen resolution, and Windows display scaling.
