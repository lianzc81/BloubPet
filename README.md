# 桌宠Bloub · BloubPet

<img src="docs/icon.png" width="88" alt="BloubPet 图标">

一款轻量的 Windows 原生桌面宠物，源于 [Bloub](https://github.com/jeremy-prt/bloub)，在其形态与动画引擎基础上增加桌面交互。平时无需浏览器、联网或安装。

![视线与倒计时预览](docs/gaze.png)

**轻量、独立、离线可用。** 宠物本体不会追着鼠标走，只会用眼睛回应你。

## 使用

从 [Releases](https://github.com/lianzc81/BloubPet/releases) 直接下载 `BloubPet.exe`（Windows x64）并双击运行；也可下载 ZIP 包后解压。同一桌面会话只允许运行一个实例，重复启动不会产生第二只桌宠。升级前请先退出旧版；已有设置将继续沿用。

| 操作 | 效果 |
|---|---|
| 单击 | 兴奋表情 |
| 双击 | 疑惑表情 |
| 三击 | 彩色星环 Orbit 动画，结束恢复原形 |
| 长按 | 害羞表情 |
| 四击 | 生气表情 |
| 拖动 | 移动宠物 |
| 快速接近 | 害怕表情（全屏/近距离） |
| 右键 | 设置与关于 |

右键菜单支持 8 种形状、12 种颜色、全屏/近距离视线追踪、自动情绪、ZH/EN、下班倒计时、始终置顶、捕捉光点小游戏与退出。近距离模式下离开宠物后，视线居中并偶尔自然扫视。设置自动保存在本地（沿用 %APPDATA%\BloubDesk\settings.ini，以兼容旧版）。

## ⏳ 下班倒计时

右键宠物 → **下班倒计时（Work countdown）**：

1. 点击「显示倒计时」开启或关闭。开启后头顶出现圆角数码管。
2. 点击「设置下班时间」，输入 24 小时制时间（例如 `18:00`），默认 18:00。
3. 倒计时按本地时间每秒更新，到点后显示 `00:00:00`，次日自动重新计时。

不需要时可随时隐藏，设置会自动保存。

![下班倒计时演示](docs/countdown.gif)

## 检查更新

右键 → 关于 → **检查更新**。关于页使用原生 Windows 弹窗并显示当前版本号；主动点击后，通过 GitHub 公开 Releases API 检查是否有更高版本。有更新时会显示新版本号，确认后直接从对应 GitHub Release 下载单文件 EXE 到系统下载文件夹，校验官方资产的文件大小及 SHA-256；校验失败不保留 EXE。下载完成后退出旧版、运行新 EXE 即可，无需解压，也不会自动运行或覆盖正在使用的程序。正常待机不访问网络。

## 🎬 互动预览

| 视线追踪 | 三连击 · 星环 |
| :---: | :---: |
| ![鼠标视线跟随](docs/gaze.gif) | ![原版 Orbit 星环动画](docs/orbit.gif) |
| 全屏/近距离两种模式 | 动画结束恢复选定形态 |

GIF 使用实际程序渲染与动画帧生成，为离线功能预览。

## 构建（Linux x86-64）

构建环境需要 Node.js 24、Python 3、Pillow、GCC、GNU binutils（需支持 PE x86-64）、librsvg、libcairo、libgobject 和 `file`。例如 Debian/Ubuntu 安装依赖（Node.js 24 另外安装）：

```sh
sudo apt install gcc binutils python3 python3-pil librsvg2-2 libcairo2 libglib2.0-0 file
bash build.sh
```

脚本生成动画图集与眼睛矩阵，执行逻辑测试，然后生成独立 Windows x64 PE 文件 `BloubPet.exe`。图片为实际渲染的离线预览，已验证逻辑及 PE 链接，Windows GUI 尚未独立实机验证。

## About / 作者
 
项目仓库：[lianzc81/BloubPet](https://github.com/lianzc81/BloubPet)。

- 原作：Jérémy Perret（MIT）, [jeremy-prt/bloub](https://github.com/jeremy-prt/bloub)，基于 commit `b4bb3c1`。
- Windows 适配：lianzc81（功能设计）& dot（开发）。
- 特别鸣谢：苗蛋。
- 保留原项目 [MIT 许可](LICENSE)。许可针对原项目代码，不代表对其参考的第三方形象取得授权。非 x.ai 官方项目。
