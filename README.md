# Flappy Bird · 点一下，再飞远一点

一只小鸟，一排管道，一次次“这局一定能过去”。这是对 [2014 年初走红的经典游戏 Flappy Bird](https://www.vam.ac.uk/blog/projects/waking-up-flappy-bird-adventures-in-preserving-a-viral-game) 的桌面复刻，使用 SDL2 实现：点击鼠标向上飞，穿过管道得分，碰到障碍就再来一局。

仓库提供 C 与 C++17 两种语言实现，其中 C++17 版可以单独下载、编译和提交。

## 选择版本

| 版本 | 位置 | 构建方式 | 适合谁 |
| --- | --- | --- | --- |
| **C++17 版** | [`cpp/`](cpp/) | CMake | 想直接体验、阅读 C++ 实现或提交独立源码包的读者 |
| C 语言版 | 根目录 `src/`、`include/` | Makefile | 想阅读 C 语言游戏实现的读者 |

**推荐先读 [C++ 版 README](cpp/README.md)**：从 Ubuntu 依赖安装、编译运行，到游戏规则、代码导读和源码打包，都在里面。`cpp/` 自带素材，不需要父目录文件。

## 怎么玩

- 菜单按左右方向键切换小鸟颜色，点击鼠标进入三秒准备倒计时；再次点击可以跳过准备。
- 飞行时点击鼠标左键跳跃，每通过一组管道得 1 分。
- 空格、P 或 Pause 暂停 / 继续；空格不是跳跃键。也可以点击暂停、继续按钮。
- C++ 版按 F11 在全屏和窗口模式之间切换。
- 撞到管道、地面或屏幕上沿，本局结束。点击鼠标返回菜单。
- Esc 或关闭窗口退出。

## C++ 版：以后如何启动（Windows + WSL2）

已经按下文编译过、项目位于 `D:\github\Flappy-Bird` 时，在 **Windows PowerShell** 中执行：

```powershell
wsl -d Ubuntu -- /mnt/d/github/Flappy-Bird/cpp/build/flappy_bird_cpp
```

无需每次重新安装依赖或编译，也无需启动单独的 Ubuntu 虚拟机。程序在 WSL Ubuntu 中运行，窗口通过 WSLg 显示在 Windows 桌面上。源码位置或 WSL 发行版名称不同时，请修改命令中的路径或 `Ubuntu`。

如果已经进入 **WSL Ubuntu 终端**，则直接运行：

```bash
/mnt/d/github/Flappy-Bird/cpp/build/flappy_bird_cpp
```

不要在 Ubuntu 终端中执行上面的 `wsl` 命令。完整的环境区别、首次构建与故障排查见 [C++ 版 README](cpp/README.md)。

## C++ 版：第一次编译

在 Ubuntu 图形桌面的终端安装依赖：

```bash
sudo apt update
sudo apt install -y build-essential cmake pkg-config \
    libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev
```

在仓库根目录执行：

```bash
cmake -S cpp -B cpp/build -DCMAKE_BUILD_TYPE=Release
cmake --build cpp/build -j2
./cpp/build/flappy_bird_cpp
```

完整说明和常见问题见 [cpp/README.md](cpp/README.md)。

## C 语言版：编译运行

安装相同的 SDL2 开发包后，在仓库根目录执行：

```bash
make
./flappy_bird
```

C 语言版使用 Makefile，需从仓库根目录运行，才能找到 `assets/` 和 `data/highscore.txt`。两种语言实现分别构建，最高分存档互不影响。

## 仓库结构

```text
Flappy-Bird/
├── assets/       # C 语言版素材
├── data/         # C 语言版最高分
├── include/      # C 语言版头文件
├── src/          # C 语言版实现
├── Makefile
└── cpp/          # 独立 C++ 项目，含自己的素材、构建配置和 README
```

图片、角色和场景素材的来源记录为 CSDN Blog；具体来源与授权信息尚不完整，未在此重新声明素材许可证。
