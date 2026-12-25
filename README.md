<div align="center">

# BloubPet

**一只会眨眼、会打盹，还能捏着玩的 Windows 桌宠。**

[**下载 BloubPet.exe**](https://github.com/lianzc81/BloubPet/releases/latest/download/BloubPet.exe) · [版本记录与 ZIP](https://github.com/lianzc81/BloubPet/releases) · [使用指南](docs/GUIDE_ZH.md) · [English](README_EN.md)

Windows x64 · 双击运行，无需安装 · 可离线使用

</div>

## 把鼠标凑近一点

| 逗逗它 | 捏一捏，拖一拖 |
| :---: | :---: |
| <img src="docs/preview/gaze.gif" width="270" alt="Bloub 待在原地，眼睛跟着附近的鼠标指针转动"> | <img src="docs/fast/elastic-preview.webp" width="350" alt="经典和毛绒两种外观下，Bloub 被按住、拖动和松开时的回弹效果"> |
| 绕着它画个圈，它待在原地，眼睛跟着指针转。突然靠近，还会吓它一跳。 | 按住它，身体会变扁。拖到桌面一角再松手，它就弹回原来的形状。 |

试着连点三下，Bloub 身边会转起一圈星星。要是连点四下，它可就生气了。

平时它会眨眨眼、四处张望。用「自动情绪」时，你离开电脑一阵子，它也会慢慢合上眼睛。等你回来动动鼠标，它就醒了。

## 捏一只自己喜欢的 Bloub

右键选「形状」和「颜色」，再勾上「毛绒效果」。试试给一朵云换上紫色绒毛，或者给奶油色的小水滴配一双黑眼睛。

<p align="center">
  <img src="docs/fast/plush-preview-v025.webp" width="780" alt="圆形、鹅卵石、圆角方形、胶囊、三角形、六边形、云朵和水滴的平面与毛绒外观对比">
</p>

8 种形状都能搭配 [12 种颜色](docs/fast/color-preview-v025.webp)，还可以单独选[白眼睛或黑眼睛](docs/fast/eye-colors-v025.webp)。喜欢它得意的小表情？右键打开「表情」，就能从 [16 种表情](docs/fast/expression-preview.webp) 里挑一种固定下来。

## 把作息和习惯告诉它

右键点击 Bloub 就能找到这些设置。只想在桌上养只小团子，也可以把倒计时和提醒都关掉。

| 想做什么 | 在右键菜单里怎么选 |
| --- | --- |
| 按时吃饭 | 在「午饭倒计时」里设好午休起止时间并开启。到点它会[端起碗吃面](docs/fast/lunch.webp)，头顶显示剩余午休时间。 |
| 提醒自己起身 | 在「久坐提醒」里选 30、45、60 或 90 分钟，勾选「开启久坐提醒」。到点它会伸个懒腰，不弹窗也不发声。 |
| 准点下班 | 在「下班倒计时」里设置工作日和上下班时间，勾选「开启」。 |
| 点到它身后的按钮 | 勾选「鼠标穿透」。想再摸摸它，右键任务栏托盘里的 BloubPet 图标，取消勾选即可。 |
| 看视频或玩游戏 | 勾选「全屏时自动隐藏」，退出全屏后它会回来。 |

**找不到 Bloub 了？** 再双击一次 `BloubPet.exe`。原来那只会重新出现，鼠标穿透也会关闭，不会多养一只。

<details>
<summary>下班倒计时结束后会发生什么？</summary>

Bloub 会问你想怎么回家。选地铁、自行车、汽车或火箭，离场动画播完后程序就会退出。想让它留下，点「暂不离开」即可。

右键点击 Bloub，选择「下班倒计时 → 预览离场动画」可以随时试玩。预览结束后，Bloub 会回到原位。

<p align="center">
  <img src="docs/fast/departure.gif" width="720" alt="Bloub 搭地铁、骑自行车、开车或坐火箭离开桌面">
</p>

</details>

## 开发与致谢

BloubPet 使用 C 和 Win32 开发，设置保存在本机。日常使用无需联网，手动检查更新和下载新版时才会访问 GitHub。页面动图由程序离线渲染。

[从源码构建](docs/GUIDE_ZH.md#技术与构建) · [完整操作说明](docs/GUIDE_ZH.md#使用指南) · [反馈问题或建议](https://github.com/lianzc81/BloubPet/issues)

由 [lianzc81](https://github.com/lianzc81) 基于 Jérémy Perret 的 [Bloub](https://github.com/jeremy-prt/bloub) 开发。毛绒纹理来自 [MeowSora / Synthetify Labs](https://github.com/meowsora/bloub)。特别感谢 Miaodan。

[MIT 许可证与版权声明](LICENSE) · [毛绒素材授权](assets/plush/LICENSE)
