# OpenglWindow

> **一个完全用 Qt 6 实现的 OpenGL 交互式学习工程。**  
> 以 `QOpenGLWidget` 为画布、`QDockWidget` 组织多面板，把 LearnOpenGL 风格的知识点做成 **7 章、78 个可运行示例**：统一相机、实时参数面板、逐例备注，打开就能看、能改、能对照。  
> Qt 负责壳、交互、资源与数据结构，OpenGL 负责渲染——这不是「一个 GL 窗口配几个按钮」，而是一套完整的 Qt 桌面学习工具。

![Qt 6](https://img.shields.io/badge/Qt-6.x-41CD52?logo=qt&logoColor=white)
![OpenGL](https://img.shields.io/badge/OpenGL-3.3%20Core-5586A4)
![C++](https://img.shields.io/badge/C++-17-00599C)
![CMake](https://img.shields.io/badge/CMake-≥3.20-064F8C)
![Assimp](https://img.shields.io/badge/Assimp-模型加载-orange)
![GLM](https://img.shields.io/badge/GLM-数学库-blueviolet)

---

## 为什么推荐这个项目

### 1. 整个桌面应用都是 Qt 做的

OpenGL 只是这里的渲染引擎，**真正的工程骨架是 Qt 6 Widgets**：

- **`QOpenGLWidget` 统一画布**：`GLWidget` 基类统一 `initializeGL / resizeGL / paintGL` 生命周期，78 个示例只实现 `custom_initializeGL()` / `custom_paintGL()` 钩子，不各起一套窗口。
- **`QDockWidget` 组织界面**：左侧章节、右侧示例栏、相机设置、模型信息都是可停靠面板；`mainwindow.ui` 与 `glDockWidget.ui` 用 Qt Designer 管布局。
- **信号与槽串起交互**：章节按钮 → 示例列表 → 参数控件 → 画布刷新，全项目有 270+ 处 `connect()`，交互逻辑不靠手写轮询。
- **Qt 资源系统 `res.qrc`**：209 个着色器、贴图与模型打包进程序，分发时不用额外带素材目录。
- **Qt 的 OpenGL 封装与原生 GL 对照**：`QOpenGLShaderProgram / QOpenGLBuffer / QOpenGLVertexArrayObject / QOpenGLTexture / QOpenGLFramebufferObject` 管理 GPU 资源，`QMatrix4x4 / QVector3D` 做数学运算；`1.7 Texture` 用原生 GL，而 `1.8 TextureWidget` 用 `QOpenGLTexture`，正好对照学习。
- **自定义控件统一手感**：`SliderWithLabel`、`PositionSpinbox`、`ColorButton` 让「示例参数」面板在不同章节长得一样；`QTextEdit` 只读展示示例备注。

可以说：**Qt 决定了这个项目的形态——可停靠、可调参、可复用、资源自包含**；换成裸 GLFW 就只剩一个个独立 demo，不再有这套工作台。

### 2. 不是代码堆，而是一张「可操作的知识地图」

每个示例都有：

- **统一编号**：`1.1`、`5.16`，和章节结构一一对应；
- **中英文标题**：中文在前、英文原名在后，既好读又能对齐 LearnOpenGL 原文；
- **示例参数面板**：滑块 / 自旋框直接改光源、材质、速度、数量等；
- **示例备注**：说明「演示什么 / 怎么操作 / 容易踩什么坑」。

右栏顶部始终显示当前示例，例如 `5.16 屏幕空间环境光遮蔽 SSAO`，不会点着点着就不知道自己在哪。

### 3. 覆盖完整，从三角形到 PBR

| 章节 | 示例数 | 主要内容 |
| --- | ---: | --- |
| 第 1 章 入门 | 20 | 三角形、EBO、着色器插值、纹理、变换、坐标系统、自由相机、复习 |
| 第 2 章 光照 | 17 | Phong 漫反射/镜面、材质、光照贴图、平行光/点光/聚光、多光源、复习 |
| 第 3 章 模型加载 | 1 | Assimp 加载 obj 模型，配套模型信息栏 |
| 第 4 章 高级 OpenGL | 19 | 深度/模板/混合/面剔除、帧缓冲、天空盒、几何着色器、实例化、MSAA |
| 第 5 章 高级光照 | 16 | Blinn-Phong、伽马、阴影映射、软阴影、法线/视差贴图、HDR、Bloom、延迟着色、SSAO |
| 第 6 章 PBR | 3 | PBR 光照、漫反射辐照度、镜面 IBL |
| 第 7 章 实战 | 2 | 调试输出、文本渲染 |

**合计 78 个示例**。完整编号与备注集中在 `OpenglGui/Src/ExampleRegistry.cpp`。

### 4. 一套相机贯穿所有示例

`CameraUtil` 是全局共用的相机系统，所有示例共享同一套操作习惯：

| 操作 | 效果 |
| --- | --- |
| 鼠标左键拖动 | 旋转视角 |
| 滚轮 | 前后移动 |
| `W` / `A` / `S` / `D` | 前 / 左 / 后 / 右平移 |
| `Q` / `E` | 禁用 / 启用键鼠控制 |
| `C` | 重置相机 |
| `P` | 看向原点 |

相机面板还能直接编辑位置 `X/Y/Z`、yaw、pitch、fov，并提供「看向原点」「重置相机」按钮。它不只是一段示例代码，而是整个项目的公共基础设施。

### 5. 对照式学习做得细

- `1.7 Texture` vs `1.8 TextureWidget`：原生 GL 调用与 Qt 封装对照；
- `2.3 镜面反射` vs `2.5 逐顶点光照`：逐片元与逐顶点着色对照；
- `4.15 小行星带` vs `4.16 小行星带-实例化`：普通绘制与实例化对照；
- `4.17 MSAA` vs `4.18 离屏 MSAA`：默认帧缓冲与自定义帧缓冲对照；
- 各章末尾都有「复习」示例，把前面的零件拼回一个完整场景。

### 6. 资源基本自包含

仓库自带 `3rd/glm`、`3rd/assimp`，以及 `Resources/` 下的着色器、贴图、模型（含 nanosuit），并通过 `res.qrc` 打进 Qt 资源系统。大部分示例 clone 后即可运行，不需要再到处找素材。

---

## 快速开始

### 环境要求

- Windows 10 / 11
- Visual Studio 2022（MSVC，建议 x64）
- CMake ≥ 3.20
- Qt 6（Core、Gui、OpenGL、OpenGLWidgets、Widgets），例如 Qt 6.7.1 MSVC 64-bit
- Git

> **Qt 是核心依赖，不是可选项**：Widgets 负责界面，OpenGL / OpenGLWidgets 负责画布，Core / Gui 负责资源与事件；CMake 通过 `find_package(Qt6 ...)` 和 `qt_add_executable` 构建整个程序。

> 项目当前按 MSVC + Qt 6 配置，Assimp 的 `assimp-vc142-mt.lib/.dll` 已放在 `3rd/assimp` 中，构建时会自动把 DLL 拷到输出目录。

### 构建与运行

```bash
git clone <你的仓库地址> OpenglWindow
cd OpenglWindow

cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target OpenglGui
```

产物：

```text
build/Bin/Release/OpenglGui.exe
```

如果 CMake 找不到 Qt，可显式指定：

```bash
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 \
  -DCMAKE_PREFIX_PATH=D:/dev/Qt/6.7.1/msvc2019_64
```

---

## 界面怎么用

```text
┌──────────┬──────────────────────────────┬──────────────┐
│ 左侧章节  │      QOpenGLWidget 画布       │ 示例栏        │
│ 入门/光照 │  实时渲染 + 自由相机            │ ├ 当前示例标题│
│ 模型/高级 │                              │ ├ 示例参数    │
│ PBR/实战  │                              │ └ 示例备注    │
├──────────┤                              ├──────────────┤
│ 相机设置  │                              │ 模型栏（模型章）│
└──────────┴──────────────────────────────┴──────────────┘
以上均为 QDockWidget 面板，布局由 .ui 文件管理。
```

1. 点左侧章节按钮（如「高级光照」）；
2. 在右栏「示例栏」中点具体条目（如 `5.16 屏幕空间环境光遮蔽`）；
3. 在「示例参数」里拖滑块，观察中间画布实时变化；
4. 看「示例备注」搞清楚背后的原理和坑；
5. 用鼠标 / 键盘在画布里绕着场景看。

第 3 章加载模型时，左下的「模型栏」会显示模型列表、网格信息、包围盒尺寸、体积与面积等数据。

---

## 目录结构

```text
OpenglWindow/
├─ CMakeLists.txt                 # 顶层构建入口
├─ OpenglGui/
│  ├─ CMakeLists.txt               # 目标、资源与依赖配置
│  ├─ Src/
│  │  ├─ Chapter01_Bird/           # 第 1 章：入门
│  │  ├─ Chapter02_Lighting/       # 第 2 章：光照
│  │  ├─ Chapter03_Model/          # 第 3 章：模型加载
│  │  ├─ Chapter04_AdvancedOpenGL/ # 第 4 章：高级 OpenGL
│  │  ├─ Chapter05_AdvancedLighting/# 第 5 章：高级光照
│  │  ├─ Chapter06_PBR/            # 第 6 章：PBR
│  │  ├─ Chapter07_InPractice/     # 第 7 章：实战
│  │  ├─ utils/                    # CameraUtil、Mesh、ModelUtil、IBLUtil 等
│  │  ├─ MyUtils/                  # SliderWithLabel、PositionSpinbox、ColorButton 等
│  │  ├─ mainwindow.ui             # 主窗口与 QDockWidget 布局
│  │  ├─ glDockWidget.ui           # 右栏示例列表/参数/备注布局
│  │  ├─ Manager.*                 # 章节/示例切换中枢（信号槽驱动）
│  │  ├─ glWidget.*                # QOpenGLWidget 基类，统一绘制流程
│  │  ├─ glDockWidget.*            # 右栏：示例列表、参数、备注
│  │  └─ ExampleRegistry.*         # 全项目示例元数据
│  ├─ Resources/
│  │  ├─ shaders/                  # 209 个 GLSL 330 core 文件
│  │  ├─ textures/                 # 贴图
│  │  └─ objects/                  # obj / mtl / blend 模型
│  ├─ 3rd/
│  │  ├─ glm/                      # 数学库
│  │  └─ assimp/                   # 模型加载库与 DLL
│  └─ res.qrc                      # Qt 资源清单
```

---

## 想加一个示例？

保持「四件套」一致即可：

1. 在对应 `Chapter0X_*/` 下加 `.h/.cpp`，继承 `GLWidget` 实现 `custom_initializeGL()` 与 `custom_paintGL()`；
2. 在 `OpenglGui/CMakeLists.txt` 的 `SRC` 列表里登记源文件；
3. 在对应章节的 `.ui`（Qt Designer 的 dock UI）里加按钮，并在 `Manager` 里用信号槽接上工厂；
4. 在 `ExampleRegistry.cpp` 里补一条 `{key, code, 中文标题, English, 备注}`。

编号规则是 `<章节号>.<章内序号>`，标题风格是「编号 + 中文标题 + English」，个数类参数不要显示小数。照着已有条目复制改即可。

---

## 状态与边界

- 本 README 按当前 `main` 分支统计：**7 章 / 78 个示例**。
- 着色器统一使用 `#version 330 core`，目标 OpenGL 3.3 Core。
- 目前以 Windows + MSVC + Qt 6 为主；**整个应用依赖 Qt Widgets / Qt OpenGL**，换平台时需要同时适配 Qt 与 Assimp 库配置。
- 仓库暂未包含 `LICENSE`；对外分发或引用代码前请先确认授权。

---

## 一句话推荐

如果你正在学 OpenGL，又不想每次都「改代码 → 编译 → 跑 → 截图 → 猜」，这个项目**用 Qt 6 把 78 个知识点做成了可调参数、带备注、共用相机的桌面实验台**——既能系统过一遍 LearnOpenGL，也能回头查某个效果到底怎么调出来的；而且它本身就是一份「Qt 如何承载 OpenGL 学习/工具链」的完整参考。
