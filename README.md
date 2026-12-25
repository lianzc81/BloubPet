<div align="center">

# BloubPet

**一只陪你吃午饭、坐火箭下班的 Windows 桌宠。**

[**下载 BloubPet.exe**](https://github.com/lianzc81/BloubPet/releases/latest/download/BloubPet.exe) · [版本记录与 ZIP](https://github.com/lianzc81/BloubPet/releases) · [使用指南](docs/GUIDE_ZH.md) · [English](README_EN.md)

Windows x64 · 双击运行，无需安装 · 可离线使用

</div>

## 下班啦！今天想怎么回家？

下班倒计时一归零，Bloub 头顶就会冒出一个小气泡。你可以让它搭地铁、骑自行车、开车，或者干脆坐火箭，从屏幕顶上飞走。

<p align="center">
  <img src="docs/fast/departure.gif" width="720" alt="Bloub 跳上地铁、自行车和汽车离开桌面，或坐火箭向上飞出屏幕">
</p>

**现在就想试试？** 双击打开 `BloubPet.exe`，右键点一下 Bloub，选 **下班倒计时 → 预览离场动画 → 火箭**。预览结束，它会回到原位。

到了真正的下班时间，选好交通工具，动画播完 BloubPet 就会退出。还想让它陪一会儿，点「暂不离开」就好。

## 跟 Bloub 过一天

| 摸摸它 | 一起吃午饭 |
| :---: | :---: |
| <img src="docs/fast/elastic-preview.webp" width="350" alt="按住 Bloub 会把它压扁，拖动再松手，身体会弹回原样"> | <img src="docs/fast/lunch.webp" width="350" alt="开饭倒计时结束，Bloub 端起面碗，头顶显示剩余午休时间"> |
| 按住会变扁，拖起来软乎乎的，一松手又弹回原样。 | 到了饭点，它会端起碗，隔一会儿嗦一口面。 |

**它的眼睛会跟着鼠标走。** 你把 Bloub 放在哪儿，它就待在哪儿。靠近它试试，慢慢挪动鼠标，再突然冲过去，它还会吓一跳。连点三下会出现星环，连点四下它就生气了。

**你忙久了，它先伸个懒腰。** 开启久坐提醒后，每到该起身的时候，Bloub 就会蹦两下，头顶亮起「活动一下」。没有弹窗，也没有提示音。

**你离开一会儿，它也会打盹。** 在自动情绪下，电脑闲置一段时间，Bloub 会慢慢合上眼睛。等你回来动动鼠标，它又会醒来。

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
| 准点下班 | 在「下班倒计时」里设置工作日和上下班时间，勾选「开启」。 |
| 按时吃饭 | 在「午饭倒计时」里设好午休起止时间并开启。饭前看开饭倒计时，吃饭时看剩余午休时间。 |
| 提醒自己起身 | 在「久坐提醒」里选 30、45、60 或 90 分钟，勾选「开启久坐提醒」。计时暂停时，菜单里会写明原因。 |
| 点到它身后的按钮 | 勾选「鼠标穿透」。想再摸摸它，右键任务栏托盘里的 BloubPet 图标，取消勾选即可。 |
| 看视频或玩游戏 | 勾选「全屏时自动隐藏」，退出全屏后它会回来。 |

**找不到 Bloub 了？** 再双击一次 `BloubPet.exe`。原来那只会重新出现，鼠标穿透也会关闭，不会多养一只。

## 开发与致谢

BloubPet 使用 C 和 Win32 开发，设置保存在本机。日常使用无需联网，手动检查更新和下载新版时才会访问 GitHub。页面动图由程序离线渲染。

[从源码构建](docs/GUIDE_ZH.md#技术与构建) · [完整操作说明](docs/GUIDE_ZH.md#使用指南) · [反馈问题或建议](https://github.com/lianzc81/BloubPet/issues)

由 [lianzc81](https://github.com/lianzc81) 基于 Jérémy Perret 的 [Bloub](https://github.com/jeremy-prt/bloub) 开发。毛绒纹理来自 [MeowSora / Synthetify Labs](https://github.com/meowsora/bloub)。特别感谢 Miaodan。

[MIT 许可证与版权声明](LICENSE) · [毛绒素材授权](assets/plush/LICENSE)
