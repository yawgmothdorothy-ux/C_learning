# OpenCV 2.8 课前作业

2026-10-21，在 Ubuntu 上使用 C++、CMake 和 OpenCV 完成的引导式学习练习。保留个人注释、试验参数和待学习项，不将跟随完成等同于独立掌握。

培训材料及测试图片来源：[感知算法组线下培训文档 · 2.8 OpenCV](https://cm-robot.feishu.cn/wiki/ChcowHLU7iPiHWkLEN9cVQudnMe)。图片来自材料，仅作为本次学习输入，不主张原创。

## 当前进度

| 内容 | 进度 |
| --- | --- |
| 作业一：灰度化、滤波、边缘检测、轮廓提取 | 已运行并保存结果 |
| 作业二：HSV 红色筛选、闭运算、轮廓与红框 | 已在给定图片上运行并保存结果 |
| 开运算及开闭组合对比 | 待下次学习 |
| 其他图片、光照下的验证及多候选目标筛选 | 未完成 |
| 视频、作业问卷提交 | 本次未处理 |

## 文件

| 文件 | 用途 |
| --- | --- |
| `test.cpp` | 作业一完整学习程序，显示多个中间结果窗口 |
| `red_cup.cpp` | 作业二程序，只显示最终红杯框选窗口 |
| `testp.jpeg` | 给定杯子测试图片，527×350 像素 |
| `contours.png` | 作业一轮廓叠加图 |
| `red_cup_result.png` | 作业二红框结果图 |
| `archive/test_2026-10-21_original.cpp` | 作业一原始源码备份，保留当时的绝对路径，不参与构建 |
| `学习复盘_2026-10-21.md` | 学习内容、错误记录与下一次起点 |

原有个人注释保留；订正通过额外注释或学习记录说明。当前 test.cpp 只调整了输入、输出路径为相对路径，原始版本在 archive 中保留。

## 环境

本机验证环境：Ubuntu、G++ 15.2.0、CMake 4.2.3、OpenCV 4.10.0，使用 Unix Makefiles。

构建需要 C++ 编译器、CMake、构建工具，以及 OpenCV 的 `core`、`imgcodecs`、`imgproc`、`highgui` 开发模块；Ubuntu 开发包为 `libopencv-dev`。显示窗口需要可用的图形桌面环境。

## 构建和运行

**先进入本目录 `opencv_practice`，再执行：**

```bash
cmake -S . -B build
cmake --build build
./build/red_cup
```

作业一完整演示：

```bash
./build/opencv_test
```

在图片窗口按任意键结束等待。两个程序会分别保存 `red_cup_result.png`、`contours.png`，再次运行会覆盖同名结果文件。

相对路径依据当前工作目录，而不是可执行文件位置。从本目录执行 `./build/red_cup` 能找到 `testp.jpeg`；先进入 build 再执行 `./red_cup` 则不能找到上级图片。

## VS Code

从仓库根目录打开 VS Code：

- Ctrl+Shift+B 默认配置并构建 OpenCV 练习。
- “运行 OpenCV 练习（CMake）”运行 red_cup。
- “运行轮廓完整演示（多窗口）”运行 opencv_test。
- 不使用“运行当前 C++ 文件”或 Code Runner 构建这个第三方库工程，它们是单文件入口。

CMake 导出 `build/compile_commands.json`，仓库工作区设置用它向 IntelliSense 提供真实头文件路径。首次打开先配置工程，再等待索引更新。

## 处理流程

作业一：BGR 原图 → 灰度化 → 5×5 高斯模糊 → Canny（50、200）→ 外轮廓 → 紫色轮廓叠加并保存。

作业二：BGR → HSV → 两段 inRange → 按位或 → 3×3 矩形结构元素闭运算 → 外轮廓 → boundingRect → 原图 clone 上画红框并保存。

红色阈值为 H=0～10 或 170～179，S=100～255、V=50～255。它们是本图的试验参数，不是通用颜色标准。

闭运算先膨胀后腐蚀，用于修补部分小黑洞和缺口；尚未加入开运算。

当前检查 contours 非空后使用 contours[0]。本图提取到一条外轮廓；多个红色区域时，第一条不保证是杯子。单一外轮廓也不能证明物体被完整、准确识别。

## 结果

### 作业一：轮廓叠加

![杯子轮廓叠加结果](contours.png)

### 作业二：红杯框选

![红杯框选结果](red_cup_result.png)

红框是轴对齐包围矩形，会包含杯身和把手间的背景，以及可能重叠的其他物体像素；不代表框内每个像素都属于红杯。

## 下一次

1. 通过独立实验巩固当前工作目录与相对路径、Mat 共享数据与 clone。
2. 学习开运算去除小白噪点，以及核尺寸和运算顺序的影响。
3. 再尝试另一张图片，观察阈值与多轮廓选择的局限。

`build/` 已由 .gitignore 排除；保留源码、输入图、结果图和说明供复现。
