# 我选左边那滴

> 七岁那年，左边那滴归我，右边那滴归我哥。  
> 车到站了，比赛还差一个答案。

一对兄妹在公交车窗上挑了两滴雨，约好谁先滑到窗沿谁就赢。可雨滴偏偏在半路合到了一起。二十多年后，妹妹又在下班的车上看见了那场比赛。

**[下载完整影片 · 96.4 MB](https://github.com/KacaleSSS/childhood-vid/releases/download/v1.0.0/childhood-vid.mp4)**　·　**[下载分镜、字幕与创作底稿 · 138.3 MB](https://github.com/KacaleSSS/childhood-vid/releases/download/v1.0.0/childhood-vid-production.zip)**　·　[制作技术与工具](docs/制作技术与工具.md)

修订版全长 **03:40.907**，1920 × 1080，24 fps，中文叙事字幕已压入画面。音乐为 Imaginary Future 的 *We Are the Love We Give*，保留整首歌曲及尾音。人物和家庭关系均为虚构。

## 从影片找到一张底稿

在 [分镜表](production/分镜表.csv) 找到镜头，按「运动起始画面」一栏中的名字打开同名 PNG 和 TXT。PNG 是画面参考，TXT 是创作这幅画面的提示词。要看人物怎么动，再到 [镜头运动记录](production/镜头运动.json) 按 `key` 搜索。

| 成片位置 | 场景 | 制作材料 |
| --- | --- | --- |
| 00:09 | 妹妹的鞋还够不着地 | [红鞋底稿](production/画面底稿/bench_front.png) · [机位与服装提示词](production/画面底稿/bench_front.txt) |
| 00:49 | 兄妹并肩等旧电脑读条 | [两人背影](production/画面底稿/waiting.png) · [伸手挡屏幕](production/画面底稿/cover.png) |
| 01:23 | 妹妹终于跳到了另一座岛 | [蹲下](production/画面底稿/gather.png) → [腾空](production/画面底稿/flight.png) → [落稳](production/画面底稿/alight.png) |
| 02:27 | 哥哥在墙上变出一只兔子 | [妹妹与墙面](production/画面底稿/theatre.png) · [手影生成代码](production/手影投影/caster.cpp) · [关节轨迹](production/手影投影/motion.csv) |

分镜表按 **分、秒、帧** 记时。例如 `01:22:21` 表示第 1 分 22 秒再过 21 帧，即 82.875 秒。上表为播放器中便于寻找的近似时刻。

## 仓库内容

| 入口 | 内容 |
| --- | --- |
| [完整轻量分享版](film/childhood-vid.mp4) | 全片 5,302 帧，H.264 视频与 AAC 立体声 |
| [中文叙事字幕](production/原片字幕.srt) | 33 条独立字幕，方便改稿或翻译。播放分享版时无需再加载 |
| [分镜表](production/分镜表.csv) | 57 段镜头的入点、剪辑帧数、源片偏移、参考画面和制作方式 |
| [画面底稿](production/画面底稿) | 53 张参考图，每张附同名的文字提示词 |
| [镜头运动](production/镜头运动.json) | 48 条本地生成镜头的运动提示词、引导画面、种子、分辨率和帧数 |
| [手影投影](production/手影投影) | 三维手部模型、遮光动画、运动数据与重建脚本 |
| [创作札记](production/创作札记.txt) | 故事缘起、六处重拍和声音处理 |
| [制作技术与工具](docs/制作技术与工具.md) | 从静帧、视频生成、三维场景到合成和压制的工作流程 |

## 关于这个版本

[发行页](https://github.com/KacaleSSS/childhood-vid/releases/tag/v1.0.0) 提供完整轻量分享版和原始底稿 ZIP。仓库中的 `production/` 是同一份底稿的展开内容，便于逐项查看。下载后可直接播放 MP4，也可以将 CSV 和 SRT 导入剪辑软件。

底稿保留了[原始交付记录](production/文件核对.txt)。其中列出的其他导出版和 46 秒修订片段仅作制作记录。本仓库收录的影片为《我选左边那滴-修订版-分享版.mp4》，文件名简化为 `childhood-vid.mp4`。

音乐署名归原作者。仓库未附独立歌曲音源，也未授予第三方音乐的再发行许可。
