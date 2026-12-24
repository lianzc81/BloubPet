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

## 最新更新 · v0.2.1

- **自定义工作日**：默认周一至周五，右键「下班倒计时 → 工作日」可逐日勾选；非工作日自动休息。
- **生活节奏**：工作时更专注、午饭时开心、休息时逐渐困倦，鼠标互动仍保持原来的优先级。
- **全屏自动隐藏**：同屏游戏或视频全屏时隐藏，结束后自动恢复；可在右键菜单关闭。
- **久坐提醒**：可选 30 / 45 / 60 / 90 分钟，届时 Bloub 弹跳两次、伸懒腰，头顶活动提醒持续 10 秒，不弹窗、不发声。
- **系统托盘**：单击托盘图标隐藏／恢复桌宠，右键可显示、查看关于或彻底退出；隐藏期间仅进行低频状态检查。
- **响应与稳定性**：有动作时保持流畅，空闲降低刷新频率，自动隐藏时停止渲染；拖动结束后将位置限制在实际显示器内。

<img src="docs/routine-preview.png" width="780" alt="工作、午饭与休息状态的情绪联动">

### v0.2.0 回顾

- **午饭倒计时**：默认 11:30 开始、12:00 结束，可独立开启并修改时间。
- **持续午餐状态**：面碗在午饭期间持续显示，间隔吃面、休息，12:00 收起面碗；经典和毛绒外观均支持。
- **工作时间与休息状态**：上下班时间均可配置（默认 09:00–18:00）；在午饭时段优先显示剩余午休时间，其余非工作时段仅显示居中月亮。
- **雾蓝倒计时**：笔记本、暖橙面碗、青绿面碗区分不同状态，头顶显示更轻盈。
- **启动与退出优化**：重复运行唤回现有桌宠；隐藏和离场状态采用独立计时，旧实例无响应时提供提示。

### v0.1.9 回顾

- **默认近距离追踪**：首次运行时，鼠标只有靠近桌宠才会触发视线跟随；已保存的追踪偏好保持不变。

### v0.1.8 回顾

- **毛绒模式**：八种形状、十二种颜色均可在经典与毛绒外观间切换。
- **高清透明边缘**：小尺寸采用多重采样，减少白色背景上的锯齿与杂散像素。
- **菜单整理**：有子菜单的设置集中在上方，独立开关集中在下方；关于页仅保留本项目仓库链接。

## 功能体验

| 视线追踪 | 情绪与互动 |
| :---: | :---: |
| <img src="docs/gaze.gif" alt="眼睛追踪鼠标" width="280"> | <img src="docs/orbit.gif" alt="三连击触发星环" width="280"> |
| 全屏或近距离视线跟随，自然眨眼和扫视 | 自动情绪、鼠标互动及星环动画 |

| 下班倒计时 | 个性化 |
| :---: | :---: |
| <img src="docs/countdown.gif" alt="下班倒计时" width="280"> | <img src="docs/gallery.png" alt="八种形状和十二种配色" width="280"> |
| 可设置上下班时间及工作日，头顶显示实时倒计时或休息状态 | 8 种形状、12 种配色、中文 / English |

### 毛绒模式

右键勾选「毛绒模式」，即可在经典平面与柔软毛绒外观之间切换。8 种形状、12 种配色均可使用，表情、追踪、变形及下班离场保持原有互动。采用 MIT 授权的 [MeowSora PlushBot 纹理](https://github.com/meowsora/bloub)，在原生渲染器中处理，不依赖网页运行时。毛绒边缘经过多重采样与透明羽化处理，浅色桌面也能保持自然轮廓。

<div align="center">
<img src="docs/plush-preview.png" width="780" alt="经典与毛绒模式的八种形状对比">
</div>

<details>
<summary>查看白底下的毛绒细节优化</summary>

<img src="docs/plush-edge.png" width="780" alt="白色背景下原版与精修版的细节对比">

</details>

### 午饭时间 · 11:30 – 12:00

右键进入「午饭倒计时」，设置开始和结束时间并启用。暖色面碗代表距离开饭还有多久，绿色面碗代表剩余午休时间，蓝色笔记本图标代表下班倒计时。到达开饭时间，Bloub 会在原位端起面碗；整个午休期间持续保留面碗，隔一会儿吃面，休息时仍可互动。结束午休时收起面碗，不会退出程序。

<div align="center">
<img src="docs/lunch.gif" width="550" alt="经典及毛绒桌宠吃面动画">
</div>

工作日内，两项同时开启时，默认 09:00–11:30 显示开饭倒计时，11:30–12:00 显示剩余午休时间，12:00–18:00 显示下班倒计时。午饭时段优先显示剩余午休时间，即使与非工作时段重叠，也正常播放吃饭动画。其余非工作时段头顶仅显示月亮，不会倒计时至次日。菜单中的「预览吃饭动画」可随时演示完整流程（压缩预览）。

<img src="docs/clock-modes.png" width="780" alt="开饭、午休、下班倒计时和休息状态">

### 久坐提醒

右键「久坐提醒」，选择 30、45、60 或 90 分钟（默认间隔 60 分钟，功能默认关闭）；也可独立开启或关闭，并随时预览伸懒腰。提醒在所选工作日的工作时段内，根据连续电脑使用时间计时；午饭、非工作时段、全屏隐藏以及连续五分钟无输入会重置计时。Bloub 先弹跳两次，出现轻柔的动作线，再伸懒腰；头顶以小人徽标和「活动一下」替换当前倒计时，10 秒后自动恢复，也可点击提醒条提前关闭。动作不抢焦点、不弹窗，也不发声音。它不会识别人体姿势或记录键盘输入。

<div align="center">
<img src="docs/stretch.gif" width="530" alt="经典和毛绒桌宠伸懒腰">
</div>

### 下班啦！今天怎么回家？

倒计时归零后，Bloub 会在自己上方弹出轻量选择气泡（贴近屏幕边缘时自动避让），邀请你选择回家方式。地铁、自行车、汽车横向加速离开桌面，火箭点火后向上飞出。宠物会上车前蓄力、起跳并落座，自行车与汽车的车轮随行驶转动。

| 桌宠上方气泡 | 自动避让屏幕边缘 |
| :---: | :---: |
| <img src="docs/departure.png" width="220" alt="四种交通方式选择气泡"> | <img src="docs/departure-anchored.png" width="460" alt="气泡在桌宠上方显示"> |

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

系统托盘（任务栏通知区域）会显示 BloubPet 图标；如果看不到，可点击任务栏的上箭头展开隐藏图标。单击图标切换显示与隐藏，右键选择「退出」可彻底结束程序，或在桌宠右键菜单选「隐藏到托盘」。隐藏不是退出，下班倒计时仍按时间更新，不补播离场动画。

升级之前请先退出正在运行的旧版。同一桌面会话只运行一只 Bloub，重复启动不会产生第二只宠物。

### 2. 和 Bloub 互动

| 鼠标操作 | 宠物反应 |
| :--- | :--- |
| 单击 | 兴奋 |
| 双击 | 疑惑 |
| 三连击 | 星环旋转 |
| 四连击 | 生气 |
| 长按 | 害羞 |
| 拖动 | 移动宠物 |
| 快速接近 | 害怕 |
| 右键 | 打开设置菜单 |

待机时，Bloub 根据鼠标活动、靠近、停留和闲置时间自然变化情绪。无需点按来切换表情。

### 3. 自定义你的桌宠

| 右键菜单 | 功能 |
| :--- | :--- |
| **大小** | 75% / 100% / 125% / 150%，跟随系统 DPI 自动适配 |
| **形状 / 颜色** | 8 种形状、12 种颜色 |
| **语言** | 简体中文 / English |
| **视线追踪** | 全屏跟随或仅近距离跟随 |
| **午饭倒计时** | 设置开始/结束时间、预览吃饭、显示倒计时 |
| **下班倒计时** | 设置时间、预览离场、显示倒计时 |
| **久坐提醒** | 可设置间隔、开启提醒或预览伸懒腰 |
| **小游戏** | 捕捉光点（15 秒），记录最高分 |
| **毛绒模式** | 切换真实毛绒纹理，自动记住选择 |
| **自动情绪** | 根据交互和闲置状态变化表情 |
| **始终置顶** | 控制宠物是否位于其他窗口前方 |
| **全屏时自动隐藏** | 全屏时自动隐藏桌宠，退出全屏后恢复 |

右键菜单按子菜单、操作、独立开关分组，勾选项集中在下方。

不同分辨率、Windows 缩放比例和多显示器环境下，宠物、倒计时和离场弹窗会按当前屏幕的 DPI 适配。你也可以在「大小」菜单中手动微调，设置会自动保存。

首次运行默认使用近距离追踪；已保存的视线追踪设置会保留。全屏模式下，眼睛会追踪整个屏幕上的鼠标；近距离模式下，仅在鼠标靠近时追踪，远离后恢复自然的待机视线。

### 4. 设置工作时间

工作日默认周一至周五。可在「下班倒计时 → 工作日」逐日勾选；周末默认休息，手动预览不受限制。勾选「全屏时自动隐藏」，当其他应用在桌宠所在显示器全屏时自动隐藏，离开全屏后恢复，不抢占焦点。

右键 → **下班倒计时** → 「设置工作时间」，选择上班与下班时间。

- 「设置工作时间」：通过四个小时、分钟下拉框设置当天上班与下班时间（默认 09:00–18:00），确认后立即生效。
- 倒计时按本地时间每秒更新。非工作日或非工作时段（工作日的午饭除外）仅显示月亮；实际运行中到达下班时间才弹出出行选择，下班后启动不补播。
- 「预览离场动画」：随时试用四种动画，结束后宠物返回原位置。
- 隐藏倒计时即可暂停这项功能。

重复双击程序不会创建第二个桌宠，而是让已运行的桌宠重新出现。离场动画由独立计时器驱动，结束后正常退出；如果旧进程未响应，启动程序会给出提示。

### 5. 检查更新

右键 → **关于** →「检查更新」。

发现新版本时，确认后即可直接下载新版 EXE 到系统下载文件夹。程序会校验 GitHub Release 中的文件大小和 SHA-256，校验失败不会保留文件。不自动覆盖当前程序，也不会自动运行新版。

设置保存在本地的 `%APPDATA%\BloubDesk\settings.ini`，更换 EXE 后仍可沿用。此路径保留旧项目名称是为了兼容早期版本。

## 技术与构建

BloubPet 采用 C + Win32 原生窗口，将原始 Bloub 的矢量轮廓按显示器像素密度实时抗锯齿渲染；星环动画使用 432px 无损压缩图集，通过分层窗口透明显示。无需 Electron、浏览器内核或 Python 运行时。

| 项目 | 说明 |
| :--- | :--- |
| 目标平台 | Windows x64 |
| 渲染 | Win32 分层窗口、矢量抗锯齿、高清星环图集、毛绒多重采样 |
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
- **特别鸣谢：** 苗蛋

本项目保留原作 MIT 许可及版权声明，完整内容见 [LICENSE](LICENSE)。本项目非 xAI 官方项目。

<div align="center">

<img src="docs/icon.png" width="48" alt="BloubPet">
<br>
<sub>愿你每一天都能准时下班。</sub>

</div>
