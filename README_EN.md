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

## Overview · v0.2.6

- **Lightweight rendering**: draw once at native monitor resolution, independently refresh the countdown, and reduce idle, sleeping and hidden refresh overhead.

- **Expressive companion:** eight shapes, twelve colors, classic and plush styles, proximity or full-screen eye tracking, and emotions that react to the daily routine and mouse gestures.
- **Work and lunch:** configurable workdays and hours, a lunch scene, and four ways for Bloub to head home.
- **Stretch reminder:** 30 / 45 / 60 / 90-minute options, two hops, a stretch, and a ten-second reminder chip with no popup or sound.
- **Low distraction:** fullscreen auto-hide, system tray, adaptive refresh and multi-monitor support. No installation or browser runtime required.

<img src="docs/routine-preview.png" width="780" alt="Working, lunch and off-duty moods">

## Features

| Eye tracking | Interaction |
| :---: | :---: |
| <img src="docs/gaze.gif" width="280" alt="Eye tracking"> | <img src="docs/orbit.gif" width="280" alt="Orbit animation"> |
| Full-screen or proximity tracking | Automatic or 16 fixed expressions, mouse interactions and Orbit animation |

| Work countdown | Personalization |
| :---: | :---: |
| <img src="docs/countdown.gif" width="280" alt="Countdown"> | <img src="docs/color-preview-v025.png" width="280" alt="Shapes and colors"> |
| Set your working hours | 8 shapes, 12 colors, English and Simplified Chinese |

### 16 expressions

Right-click → **Expression** to choose Auto moods or a fixed expression. The gallery below is rendered by BloubPet itself.

<div align="center">
<img src="docs/expression-preview.png" width="780" alt="16 BloubPet expressions / 16 种表情">
</div>

### Plush effect

Toggle **Plush effect** in the context menu to switch between the classic and textured looks. All eight shapes and twelve colors are supported, with the same eye tracking, expressions, shape morphs, and departure interaction. The [MIT-licensed MeowSora PlushBot textures](https://github.com/meowsora/bloub) are baked into the native renderer; no browser runtime is required. Resting poses preserve the original 768px texture silhouette and translucent strands; shape changes use a continuous two-dimensional warp. White eyes are the default in both styles. Choose white or black eyes independently in the Color menu; the preference is saved, with a soft contrasting edge for similar body colors. Native supersampling keeps the fur crisp.

<div align="center">
<img src="docs/plush-preview-v025.png" width="780" alt="Eight shapes in classic and plush styles">
</div>

<details>
<summary>View refined fur edges on a white background</summary>

<img src="docs/plush-edge-v024.png" width="780" alt="Before and after edge detail on dark and light backgrounds">

</details>

### Lunch break

Open **Lunch countdown** in the context menu. Set a daily start and end time (11:30–12:00 by default). The amber bowl timer counts down to lunch; the green bowl timer shows the remaining break. The laptop icon identifies the clock-out timer. When lunch starts, Bloub enjoys a bowl of noodles right on the desktop; the bowl stays until the break ends, with periodic bites and normal interaction in between. Both classic and plush styles are supported.

<div align="center">
<img src="docs/lunch.gif" width="550" alt="Classic and plush lunch animations">
</div>

Lunch and clock-out can be enabled together on selected workdays. Lunch time always takes priority, even outside your work hours, and the lunch animation continues normally. During working hours before lunch, the timer shows the next upcoming event. At other times, only a centered crescent moon appears; no countdown to tomorrow. Preview lunch animation plays a compressed version of the full scene without changing the schedule.

<img src="docs/clock-modes.png" width="780" alt="Waiting for lunch, lunch break, clock-out timer, and off-duty state">

### Stretch reminder

The first line of the submenu shows the next reminder as minutes:seconds, or why the timer is paused. It refreshes each time the submenu opens.

Right-click **Stretch reminder** to enable a 30, 45, 60 or 90-minute interval (60 minutes by default; initially disabled), or preview the gesture. After a period of continuous computer use, Bloub hops twice with motion accents and stretches; an amber raising-arms icon and TAKE A BREAK chip temporarily replace the countdown. It lasts ten seconds or can be dismissed by clicking it, then the usual clock returns. Lunch, off-duty time, fullscreen hiding and five minutes of inactivity reset the interval. No popup, focus stealing, sound, posture detection or input logging.

<div align="center">
<img src="docs/stretch.gif" width="530" alt="Classic and plush Bloub stretching">
</div>

### Time to go!

At the end of your countdown, a compact popup anchored to Bloub invites you to choose how to go home: metro, bicycle, car or rocket. Bloub crouches, hops aboard and settles into its seat. The bike and car wheels turn as they accelerate, while the rocket ignites and launches skyward.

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
| Triple-click | Orbit (after confirming no fourth click) |
| Four clicks | Annoyed |
| Hold | Shy |
| Drag | Move, with subtle elastic lag and rebound |
| Fast approach | Scared |
| Right-click | Settings |

Find BloubPet in the Windows notification area (expand the hidden icons if necessary). Left-click to hide/show or right-click for About and Exit. Hide to tray is available in the pet context menu too. Enable Mouse pass-through to click the window behind the pet, then disable it from the tray menu to interact again. A fresh launch starts with mouse input enabled; pass-through cannot be enabled without a working tray icon.

### Settings

Right-click Bloub to choose its size (75%, 100%, 125% or 150%), shape, color, expression, language, eye tracking and countdown from the submenu group. Below the submenus are four independent toggles: Plush effect, Always on top, Hide in fullscreen and Mouse pass-through.

Pressing gently squashes the body; dragging stretches it with a subtle visual lag and a springy release. The window stays put when you let go.

<p align="center"><img src="docs/elastic-preview.gif" width="720" alt="Elastic interaction preview"></p>

<p align="center"><img src="docs/life-preview.gif" width="440" alt="Idle life preview, time accelerated"></p>

**Expression → Auto moods** (default) uses gentle breathing and variable blinks. With no desktop input, Bloub becomes drowsy, sleeps, and wakes gradually when activity returns. It occasionally stretches quietly during rest. Fixed expressions are not replaced by automatic sleep. Alternatively, pick one of 16 fixed expressions. Mouse reactions and animations still play, then return to the selected expression. Your preference is saved automatically.

Under **Color**, choose White eyes or Black eyes below the body palette. White is the default, and eye color is independent of the body color and plush effect. The choice is saved.

<img src="docs/eye-colors-v025.png" width="700" alt="White and black eyes in both styles">

New installations default to nearby eye tracking; previously saved choices are preserved. The pet, countdown and departure dialog adapt to the current monitor DPI. The size setting allows additional adjustment.

Use **Work countdown → Workdays** to select the days (Monday–Friday by default). Fullscreen auto-hide only applies to the monitor on which the pet sits; leaving fullscreen restores it without stealing focus.

Open **Work countdown** to choose work start and end from 24-hour drop-down lists (default 09:00–18:00), or preview departure. Confirming the interval takes effect immediately. Outside the chosen daily interval (except during lunch) the header shows a crescent moon; opening the app after work never replays departure. The timer uses your local time.

Launching again restores the running pet instead of creating a duplicate. Departure is driven by its own animation timer. If the previous instance is unresponsive, the launcher displays a diagnostic message.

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

- Author: [lianzc81](https://github.com/lianzc81)
- Original [Bloub](https://github.com/jeremy-prt/bloub) by Jérémy Perret
- Plush textures: [MeowSora / Synthetify Labs](https://github.com/meowsora/bloub)
- Special thanks: Miaodan

See [LICENSE](LICENSE) for the retained MIT license and copyright notice. This is not an official xAI project.

Report issues or suggest features in [GitHub Issues](https://github.com/lianzc81/BloubPet/issues). For display problems, include the application and Windows versions, screen resolution, and Windows display scaling.
