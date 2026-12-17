# Flappy Bird 
管道之间只有一小段空隙，你能连续穿过几组？

本项目用 **C++17 和 SDL2** 复刻 [2014 年初走红的经典游戏 Flappy Bird](https://www.vam.ac.uk/blog/projects/waking-up-flappy-bird-adventures-in-preserving-a-viral-game)。在不断向左移动的场景里，点击鼠标让小鸟向上扑腾，松开后它会受重力下落。规则很少，想稳稳地飞过下一组管道，却需要一点节奏感。

本目录包含完整的 C++ 源码、图片和音效。单独下载或解压本目录，就可以按照下面的步骤在 Ubuntu 上编译运行，无需父目录的其他文件。

![夜间飞行场景](docs/gameplay.png)

## 先学会飞

1. 菜单里按 **← / →**，挑一只喜欢的小鸟，再点击鼠标进入准备画面。
2. 等待三秒倒计时，或再次点击鼠标跳过准备。
3. 飞行中点击鼠标左键，让小鸟向上跳一下。每通过一组管道得 **1 分**。
4. 碰到管道、地面或屏幕上沿，本局结束。点击鼠标回到菜单，再来一局。

| 操作 | 作用 |
| --- | --- |
| 鼠标左键 | 菜单开始、跳过准备、飞行跳跃、结束后返回菜单 |
| 空格 / P / Pause | 飞行时暂停或继续，**空格不负责跳跃** |
| 左上角暂停按钮 | 暂停游戏 |
| 暂停画面中央按钮 | 继续游戏 |
| ← / → | 仅在菜单中切换小鸟颜色 |
| F11 | 切换全屏和窗口模式 |
| Esc / 关闭窗口 | 退出 |

暂停时小鸟和管道会停下，远处的背景仍然缓慢移动。程序启动时会根据本地时间选择日景或夜景；19:00 到次日 06:00 是夜间。

## 已经编译过？下次这样启动

依赖安装和编译通常只需做一次。关闭游戏或重启电脑后，直接运行程序即可；修改源码后再重新编译。

### 从 Windows PowerShell 启动 WSL 里的游戏

在 Windows 按 **Win + R**，输入 `powershell` 并回车。假设源码位于 `D:\github\Flappy-Bird\cpp`，且 WSL 发行版名称是 `Ubuntu`，执行：

```powershell
wsl -d Ubuntu -- /mnt/d/github/Flappy-Bird/cpp/build/flappy_bird_cpp
```

这条命令会启动 WSL Ubuntu 中的 Linux 程序，游戏窗口通过 WSLg 显示在 Windows 桌面上。无需另开 Ubuntu 虚拟机，也不需要提前手动打开 WSL 终端。游玩时保留终端窗口，按 Esc 或关闭游戏窗口即可退出。

**这条 `wsl` 命令在 Windows PowerShell 中执行，不是在 Ubuntu 终端中执行。** 如果项目换了位置，请相应修改路径：Windows 的 `D:\` 在 WSL 中通常对应 `/mnt/d/`。发行版名称不同则替换 `Ubuntu`，可在 PowerShell 用 `wsl -l -v` 查看。

### 已经打开 WSL Ubuntu 终端

如果提示符类似 `carina@ubuntu:~$`，且当前终端确实属于 WSL，直接执行 Linux 命令：

```bash
/mnt/d/github/Flappy-Bird/cpp/build/flappy_bird_cpp
```

普通 Ubuntu 虚拟机不一定有 `/mnt/d/`。在虚拟机或原生 Ubuntu 中，请到实际解压并编译源码的位置执行 `./build/flappy_bird_cpp`，不要照搬 Windows 磁盘路径。

## 第一次使用：在 Ubuntu 上起飞

需要 Ubuntu 图形桌面，或能够显示 Linux 图形窗口的 WSL2 / 虚拟机环境。纯 SSH 终端可以编译和跑自动测试，但不能直接显示游戏窗口。

编译要求：支持 C++17 的 G++（建议 9 或更新）、CMake 3.20 或更新、pkg-config，以及 **SDL2、SDL2_image、SDL2_mixer** 开发包。没有字体文件、Python 或游戏引擎依赖。

已在 Ubuntu 26.04 LTS（WSL2）上使用 GCC 15.2.0、CMake 4.2.3、SDL2 2.32.10、SDL2_image 2.8.8、SDL2_mixer 2.8.1 完成构建与自动测试，并在 X11 虚拟桌面验证窗口、鼠标操作、暂停恢复和退出。音效已验证解码与播放调用，未进行真实声卡听音验收。

### 第一步：安装依赖

打开 Ubuntu 终端，执行：

```bash
sudo apt update
sudo apt install -y build-essential cmake pkg-config \
    libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev
```

这些包分别提供编译器与构建工具、窗口和输入、PNG 图片加载、OGG 音效播放。使用 SDL **2**，不要替换成 SDL3。

### 第二步：进入源码目录

如果下载了整个仓库：

```bash
cd Flappy-Bird/cpp
```

如果下载的是独立源码压缩包，先解压，再进入解压后的目录。确认当前目录中同时有 `CMakeLists.txt`、`src/`、`include/` 和 `assets/`。

### 第三步：编译

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
```

第一次配置时，CMake 会检查三个 SDL 开发包。构建结束后，`build/` 内会出现程序 `flappy_bird_cpp` 和自动复制的 `assets/`。机器内存充足时，可以将 `-j2` 改成 `-j"$(nproc)"`。

### 第四步：运行

```bash
./build/flappy_bird_cpp
```

游戏启动时是 800 × 600 的窗口，可以拖动边缘调整大小，也可以按 F11 全屏，再按一次返回窗口。画面始终保持 4:3，宽屏全屏时两侧留黑边。先选颜色，再点一下鼠标，准备起飞！

程序按**可执行文件的位置**寻找 `assets/`，所以也可以从其他工作目录通过绝对路径启动。移动程序时，请把旁边的整个 `assets/` 一起带走。音频设备不可用时会报告原因，游戏仍可静音运行。

## 最高分去哪了？

最高分保存在用户数据目录，不会改动源码包中的任何文件。程序启动时会在终端打印存档路径。Ubuntu 默认通常是：

```text
~/.local/share/FlappyBird/FlappyBirdCpp/highscore.txt
```

如果设置了 `XDG_DATA_HOME`，位置会随之改变。存档不存在或内容损坏时从 0 开始；破纪录后自动保存。保存失败时终端会给出提示。关闭游戏后删除该文件即可清空记录。

## 想读代码？从这里开始

```text
.
├── CMakeLists.txt        # 构建、测试与源码打包
├── README.md
├── docs/                 # 游戏画面
├── assets/
│   ├── images/           # 背景、小鸟、管道、按钮和数字贴图
│   └── sounds/           # 五种 OGG 音效
├── include/flappy/       # 模块接口，每个接口前有用途说明
├── src/
│   ├── main.cpp         # 初始化与固定步长主循环
│   ├── Game.cpp         # 菜单、准备、飞行、结束四个场景
│   ├── Physics.cpp      # 重力、碰撞、管道移动与计分
│   ├── Input.cpp        # 输入事件排队与一次性消费
│   ├── Renderer.cpp     # 贴图和界面绘制
│   ├── Audio.cpp        # 音效加载与播放
│   └── ScoreStore.cpp   # 最高分读写
└── tests/               # 核心规则与 SDL 集成测试
```

建议从 `main.cpp` → `Game.cpp` → `Physics.cpp` 阅读。`GameState.hpp` 保存场景数据，`Config.hpp` 集中定义游戏参数。

游戏逻辑固定每秒更新 60 次，重力、起跳速度、管道间隙和生成频率集中定义在配置文件中。管道由标准容器管理，SDL 贴图、窗口和音效由 RAII 管理生命周期。调整参数时，注意速度以“一次逻辑更新”为单位，而不是每秒。

程序按可执行文件位置寻找素材，按钮绘制与点击判定共用坐标，输入事件按顺序消费。日夜背景随启动时的本地时间切换，管道端口按素材实际方向绘制。

## 检查构建与游戏规则

完成编译后执行：

```bash
ctest --test-dir build --output-on-failure
```

测试覆盖重力、碰撞边界、计分去重、管道生成、场景转换、暂停、存档与快速输入，以及全部使用中图片和五种 OGG 音效的加载。SDL 测试自动使用虚拟视频和音频驱动，无需图形桌面或声卡；它不能替代真实窗口操作和听音检查。

只编译游戏、不构建测试程序时，在配置命令中加上 `-DBUILD_TESTING=OFF`。



## 遇到问题时

| 现象 | 处理办法 |
| --- | --- |
| Ubuntu 提示 `Command 'wsl' not found` | `wsl` 启动命令应在 Windows PowerShell 中执行；Ubuntu 中直接运行 Linux 程序，不必安装同名包 |
| 找不到 `/mnt/d/...` | 确认使用的是 WSL，并核对 Windows 源码位置；普通 Ubuntu 虚拟机请使用实际解压路径 |
| 找不到 `build/flappy_bird_cpp` | 先按上文编译；独立源码包不包含编译产物 |
| 提示找不到 `CMakeLists.txt` | 当前目录不对；进入包含本 README 的源码目录 |
| `cmake` / `g++` / `pkg-config` 找不到 | 重新执行依赖安装命令 |
| 找不到 `sdl2`、`SDL2_image` 或 `SDL2_mixer` | 安装带 `-dev` 的三个包，再执行配置命令 |
| `No available video device` / 无法创建窗口 | 在 Ubuntu 图形桌面的终端启动；WSL2 需要可用的图形支持 |
| 提示无法加载 PNG | 确认程序旁有 `assets/images/`，重新构建可同步素材 |
| 没有声音 | 检查系统音量、输出设备及终端错误；声音资源位于 `assets/sounds/` |
| 提示无法保存最高分 | 检查终端打印的存档目录及其写入权限 |
| 移动源码目录后 CMake 报旧路径错误 | 换一个构建目录，例如 `cmake -S . -B build-new` |

图片素材的来源记录为 CSDN Blog
