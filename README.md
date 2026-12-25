<div align="center">

<img src="docs/banner-plush.png" alt="BloubPet · 桌面上的一点陪伴" width="100%">

# 桌宠Bloub · BloubPet

**让桌面多一点陪伴，给下班多一点仪式感。**

[![Windows x64](https://img.shields.io/badge/Windows-x64-4B83C3?style=flat-square)](https://github.com/lianzc81/BloubPet/releases)
![Native Win32](https://img.shields.io/badge/Native-Win32-6886A7?style=flat-square)
[![License: MIT](https://img.shields.io/badge/License-MIT-84A98C?style=flat-square)](LICENSE)
[![Releases](https://img.shields.io/github/v/release/lianzc81/BloubPet?style=flat-square&label=Release)](https://github.com/lianzc81/BloubPet/releases)

[**下载 EXE / Download**](https://github.com/lianzc81/BloubPet/releases/latest/download/BloubPet.exe) · [版本记录](https://github.com/lianzc81/BloubPet/releases) · [功能体验](#功能体验) · [使用指南](#使用指南) · [English](README_EN.md)

</div>

BloubPet 是一款基于 [Bloub](https://github.com/jeremy-prt/bloub) 二次开发的 Windows 原生桌面宠物。它不会追着鼠标乱跑，而是用眼睛、表情和小动作回应你；工作时安静陪伴，下班时还能和你一起离开。

单文件 EXE，无需安装、浏览器或运行时环境。正常使用可离线完成，只有主动检查更新时才联网。

## 功能概览 · v0.2.6

- **轻量渲染**：直接按显示器原生分辨率绘制，倒计时与宠物分开刷新；静止、睡眠和隐藏时降低刷新开销。
- **灵动陪伴**：8 种形状、12 种配色、经典与毛绒效果；近距离或全屏视线追踪，表情与时间、鼠标互动自然联动。
- **工作与午饭**：自定义工作日、上下班时间及午饭时间；午饭时吃面，下班可选择地铁、自行车、汽车或火箭离场。
- **久坐提醒**：可选 30 / 45 / 60 / 90 分钟，双弹跳、伸懒腰和 10 秒活动提醒条，不弹窗、不发声。
- **低打扰**：全屏自动隐藏、系统托盘、空闲降频、多屏适配；无需安装，正常使用可离线完成。

<img src="docs/routine-preview.png" width="780" alt="工作、午饭与休息状态的情绪联动">

## 功能体验

| 视线追踪 | 情绪与互动 |
| :---: | :---: |
| <img src="docs/gaze.gif" alt="眼睛追踪鼠标" width="280"> | <img src="docs/orbit.gif" alt="三连击触发星环" width="280"> |
| 全屏或近距离视线跟随，自然眨眼和扫视 | 自动情绪、16 种固定表情、鼠标互动及星环动画 |

| 下班倒计时 | 个性化 |
| :---: | :---: |
| <img src="docs/countdown.gif" alt="下班倒计时" width="280"> | <img src="docs/color-preview-v025.png" alt="十二种配色与双模式白眼睛" width="280"> |
| 可设置上下班时间及工作日，头顶显示实时倒计时或休息状态 | 8 种形状、12 种配色、中文 / English |

### 16 种表情

右键 → **表情**，可在自动情绪与任意固定表情之间切换。以下为程序实际渲染效果。

<div align="center">
<img src="docs/expression-preview.png" width="780" alt="16 BloubPet expressions / 16 种表情">
</div>

### 毛绒效果

右键勾选「毛绒效果」，即可在经典平面与柔软毛绒外观之间切换。8 种形状、12 种配色均可使用，表情、追踪、变形及下班离场保持原有互动。采用 MIT 授权的 [MeowSora PlushBot 纹理](https://github.com/meowsora/bloub)，在原生渲染器中处理，不依赖网页运行时。静态时直接保留 768px 原始毛绒素材与透明绒毛边缘，切换形状使用连续二维映射；经典和毛绒模式默认统一白眼睛；在「颜色」菜单中可独立切换白色或黑色眼睛，设置自动保存，相近颜色用柔和的轮廓光维持辨识度。原生多重采样兼顾清晰度与低开销。

<div align="center">
<img src="docs/plush-preview-v025.png" width="780" alt="经典与毛绒效果的八种形状对比">
</div>

<details>
<summary>查看深色和浅色背景下的边缘细节</summary>

<img src="docs/plush-edge-v024.png" width="780" alt="深色与浅色背景的毛绒边缘对照">

</details>

### 午饭时间 · 11:30 – 12:00

右键进入「午饭倒计时」，设置开始和结束时间并启用。暖色面碗代表距离开饭还有多久，绿色面碗代表剩余午休时间，蓝色笔记本图标代表下班倒计时。到达开饭时间，Bloub 会在原位端起面碗；整个午休期间持续保留面碗，隔一会儿吃面，休息时仍可互动。结束午休时收起面碗，不会退出程序。

<div align="center">
<img src="docs/lunch.gif" width="550" alt="经典及毛绒桌宠吃面动画">
</div>

工作日内，两项同时开启时，默认 09:00–11:30 显示开饭倒计时，11:30–12:00 显示剩余午休时间，12:00–18:00 显示下班倒计时。午饭时段优先显示剩余午休时间，即使与非工作时段重叠，也正常播放吃饭动画。其余非工作时段头顶仅显示月亮，不会倒计时至次日。菜单中的「预览吃饭动画」可随时演示完整流程（压缩预览）。

<img src="docs/clock-modes.png" width="780" alt="开饭、午休、下班倒计时和休息状态">

### 久坐提醒

右键「久坐提醒」，选择 30、45、60 或 90 分钟（默认间隔 60 分钟，功能默认关闭）；也可独立开启或关闭，并随时预览伸懒腰。子菜单顶部显示距下次提醒的分钟和秒数，或当前暂停原因；每次展开菜单刷新。提醒在所选工作日的工作时段内，根据连续电脑使用时间计时；午饭、非工作时段、全屏隐藏以及连续五分钟无输入会重置计时。Bloub 先弹跳两次，出现轻柔的动作线，再伸懒腰；头顶以小人徽标和「活动一下」替换当前倒计时，10 秒后自动恢复，也可点击提醒条提前关闭。动作不抢焦点、不弹窗，也不发声音。它不会识别人体姿势或记录键盘输入。

<div align="center">
<img src="docs/stretch.gif" width="530" alt="经典和毛绒桌宠伸懒腰">
</div>

### 下班啦！今天怎么回家？

倒计时归零后，Bloub 会在自己上方弹出轻量选择气泡（贴近屏幕边缘时自动避让），邀请你选择回家方式。地铁、自行车、汽车横向加速离开桌面，火箭点火后向上飞出。宠物会上车前蓄力、起跳并落座，自行车与汽车的车轮随行驶转动。

<div align="center">
<img src="docs/departure.gif" width="780" alt="四种离场动画同步演示">
</div>

选择交通工具后，宠物先跳上车，再驶离桌面；动画结束后退出程序。如果还想留它陪你工作，选择「暂不离开」即可。右键菜单也提供独立的离场预览，预览不会退出程序。

> 图示为程序离线渲染，并非 Windows 实机录屏。四种离场动画和贴近桌宠的选择气泡均保留。

## 使用指南

### 1. 下载并运行

1. 打开 [GitHub Releases](https://github.com/lianzc81/BloubPet/releases)，选择需要的版本。
2. 下载该版本的 **`BloubPet.exe`**，双击即可运行（Windows x64）。
3. 或下载 `BloubPet-Windows-x64.zip`，解压后运行其中的 EXE。无需安装。

系统托盘（任务栏通知区域）会显示 BloubPet 图标；如果看不到，可点击任务栏的上箭头展开隐藏图标。单击图标切换显示与隐藏，右键选择「退出」可彻底结束程序，或在桌宠右键菜单选「隐藏到托盘」。隐藏不是退出，下班倒计时仍按时间更新，不补播离场动画。右键开启「鼠标穿透」可操作桌宠下方的窗口；托盘右键取消勾选即可恢复互动。每次启动默认关闭，托盘不可用时不会开启穿透。

升级之前请先退出正在运行的旧版。同一桌面会话只运行一只 Bloub，重复启动不会产生第二只宠物。

### 2. 和 Bloub 互动

| 鼠标操作 | 宠物反应 |
| :--- | :--- |
| 单击 | 兴奋 |
| 双击 | 疑惑 |
| 三连击 | 星环旋转（确认无第四击后触发） |
| 四连击 | 生气 |
| 长按 | 害羞 |
| 拖动 | 移动宠物，身体轻微滞后并回弹 |
| 快速接近 | 害怕 |
| 右键 | 打开设置菜单 |

按住时宠物产生柔软的挤压形变，拖动方向影响轻微的弹性滞后，松手后自然回弹；窗口不会自行滑走。

<p align="center"><img src="docs/elastic-preview.gif" width="720" alt="弹性互动预览"></p>

<p align="center"><img src="docs/life-preview.gif" width="440" alt="自然生命感预览（时间快进）"></p>

默认自动情绪：Bloub 具备轻微呼吸、不等间隔眨眼、自然扫视；电脑长时间无操作时逐渐犯困、闭眼休息，恢复操作后慢慢睁眼，靠近会开心。休息状态下偶尔轻轻伸懒腰。固定表情模式不自动入睡。右键 → **表情** 可选择 16 种固定表情之一，鼠标互动和动画仍然有效，结束后恢复所选表情。设置自动保存。

### 3. 自定义你的桌宠

| 右键菜单 | 功能 |
| :--- | :--- |
| **大小** | 75% / 100% / 125% / 150%，跟随系统 DPI 自动适配 |
| **形状 / 颜色** | 8 种形状、12 种颜色；颜色菜单内可选择白色或黑色眼睛 |
| **表情** | 自动情绪 / 16 种固定表情 |
| **语言** | 简体中文 / English |
| **视线追踪** | 全屏跟随或仅近距离跟随 |
| **午饭倒计时** | 设置开始/结束时间、预览吃饭、开启 |
| **下班倒计时** | 设置时间、预览离场、开启 |
| **久坐提醒** | 查看下次提醒剩余时间、暂停状态，设置间隔或预览伸懒腰 |
| **毛绒效果** | 切换真实毛绒纹理，自动记住选择 |
| **始终置顶** | 控制宠物是否位于其他窗口前方 |
| **全屏时自动隐藏** | 全屏时自动隐藏桌宠，退出全屏后恢复 |
| **鼠标穿透** | 鼠标直接操作下方窗口，托盘右键取消勾选恢复 |

右键 → **颜色**，在配色列表下方选择白色眼睛或黑色眼睛。默认白色，独立于身体颜色和毛绒效果，设置会自动保存。

<img src="docs/eye-colors-v025.png" width="700" alt="常见配色下的白眼与黑眼对照">

右键菜单按子菜单、独立开关和操作分组，勾选项集中在下方。

不同分辨率、Windows 缩放比例和多显示器环境下，宠物、倒计时和离场弹窗会按当前屏幕的 DPI 适配。你也可以在「大小」菜单中手动微调，设置会自动保存。

首次运行默认使用近距离追踪；已保存的视线追踪设置会保留。全屏模式下，眼睛会追踪整个屏幕上的鼠标；近距离模式下，仅在鼠标靠近时追踪，远离后恢复自然的待机视线。

### 4. 设置工作时间

工作日默认周一至周五。可在「下班倒计时 → 工作日」逐日勾选；周末默认休息，手动预览不受限制。勾选「全屏时自动隐藏」，当其他应用在桌宠所在显示器全屏时自动隐藏，离开全屏后恢复，不抢占焦点。

右键 → **下班倒计时** → 「设置工作时间」，选择上班与下班时间。

- 「设置工作时间」：通过四个小时、分钟下拉框设置当天上班与下班时间（默认 09:00–18:00），确认后立即生效。
- 倒计时按本地时间每秒更新。非工作日或非工作时段（工作日的午饭除外）仅显示月亮；实际运行中到达下班时间才弹出出行选择，下班后启动不补播。
- 「预览离场动画」：随时试用四种动画，结束后宠物返回原位置。
- 隐藏倒计时即可暂停这项功能。

重复双击程序不会创建第二个桌宠，而是让已运行的桌宠重新出现，并关闭鼠标穿透以便恢复操作。离场动画由独立计时器驱动，结束后正常退出；如果旧进程未响应，启动程序会给出提示。

### 5. 检查更新

右键 → **关于** →「检查更新」。

发现新版本时，确认后即可直接下载新版 EXE 到系统下载文件夹。程序会校验 GitHub Release 中的文件大小和 SHA-256，校验失败不会保留文件。不自动覆盖当前程序，也不会自动运行新版。

设置保存在本地的 `%APPDATA%\BloubDesk\settings.ini`，更换 EXE 后仍可沿用。此路径保留旧项目名称是为了兼容早期版本。

## 技术与构建

BloubPet 采用 C + Win32 原生窗口，将原始 Bloub 的矢量轮廓按显示器像素密度实时抗锯齿渲染；星环动画使用 432px 无损压缩图集，通过分层窗口透明显示。无需 Electron、浏览器内核或 Python 运行时。

| 项目 | 说明 |
| :--- | :--- |
| 目标平台 | Windows x64 |
| 渲染 | Win32 分层窗口、矢量抗锯齿、高清星环图集、毛绒原图多重采样 |
| 网络 | 仅主动检查更新和下载时访问 GitHub |
| 配置 | 本地 INI，无需账户 |
| 许可证 | MIT |

<details>
<summary><b>从源码构建（Linux x86-64）</b></summary>

需要 Node.js 24、Python 3（Pillow、NumPy）、GCC、GNU binutils（支持 PE x86-64）、Noto Sans CJK 字体、liblz4、librsvg、libcairo 和 libgobject。

```bash
sudo apt install gcc binutils python3 python3-pil python3-numpy fonts-noto-cjk liblz4-1 librsvg2-2 libcairo2 libglib2.0-0 file
git clone https://github.com/lianzc81/BloubPet.git
cd BloubPet
bash build.sh
```

构建脚本在 `build/` 下生成中间资源，执行渲染、菜单及逻辑测试，并在仓库根目录输出独立的 Windows x64 文件 `BloubPet.exe`。

</details>

### 仓库结构

```text
src/       Windows 原生渲染、交互逻辑和上游动画引擎
assets/    图标、毛绒纹理及其授权文件
tools/     资源生成、构建与封面工具
tests/     渲染、倒计时、菜单等回归测试
docs/      功能展示图、GIF 与文档
build.sh   一键构建入口
```

`build/` 为本地生成的中间文件，不提交到 GitHub。更新 README 封面可运行 `bash build.sh --reuse-assets --banner`。

## 反馈与致谢

欢迎在 [Issues](https://github.com/lianzc81/BloubPet/issues) 提交问题或功能建议。反馈显示问题时，请附上 BloubPet 版本、Windows 版本、显示器分辨率及系统缩放比例。

- **作者：** [lianzc81](https://github.com/lianzc81)
- **原作：** [Jérémy Perret · Bloub](https://github.com/jeremy-prt/bloub)
- **毛绒纹理：** [MeowSora / Synthetify Labs](https://github.com/meowsora/bloub)
- **特别鸣谢：** Miaodan

本项目保留原作 MIT 许可及版权声明，完整内容见 [LICENSE](LICENSE)。本项目非 xAI 官方项目。

<div align="center">

<img src="docs/icon.png" width="48" alt="BloubPet">
<br>
<sub>愿你每一天都能准时下班。</sub>

</div>
