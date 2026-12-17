#include "flappy/Audio.hpp"
#include "flappy/Game.hpp"
#include "flappy/Input.hpp"
#include "flappy/Renderer.hpp"
#include "flappy/ScoreStore.hpp"
#include <SDL.h>
#include <SDL_image.h>
#include <algorithm>
#include <ctime>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
class Runtime {
public:
    // 初始化视频和 PNG 支持，音频另由 Audio 按可选设备处理。
    Runtime() {
        SDL_SetMainReady();
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
            const std::string error = SDL_GetError();
            SDL_Quit();
            throw std::runtime_error(error);
        }
        if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) == 0) {
            const std::string error = IMG_GetError();
            IMG_Quit();
            SDL_Quit();
            throw std::runtime_error(error);
        }
    }
    // 在窗口、音频和贴图析构后关闭底层库。
    ~Runtime() { IMG_Quit(); SDL_Quit(); }
    // 底层库生命周期由唯一实例管理。
    Runtime(const Runtime&) = delete;
    // 禁止复制赋值，避免提前关闭底层库。
    Runtime& operator=(const Runtime&) = delete;
};

// 将 SDL 分配的 UTF-8 路径转为文件系统路径，并释放原始字符串。
std::filesystem::path ownedPath(char* value) {
    const std::unique_ptr<char, decltype(&SDL_free)> storage(value, SDL_free);
    if (!storage) throw std::runtime_error(SDL_GetError());
    return std::filesystem::u8path(storage.get());
}

// 本地时间 19:00 至次日 06:00 使用夜景；读取时间失败时使用白天背景。
bool isNight() {
    const auto now = std::time(nullptr);
    const auto* local = std::localtime(&now);
    return local && (local->tm_hour >= 19 || local->tm_hour < 6);
}

// 运行固定 60 Hz 游戏循环，所有文件位置均与当前工作目录无关。
int run() {
    Runtime runtime;
    const auto assets = ownedPath(SDL_GetBasePath()) / "assets";
    const auto scorePath = ownedPath(SDL_GetPrefPath("FlappyBird", "FlappyBirdCpp")) / "highscore.txt";
    flappy::ScoreStore scores(scorePath);
    flappy::Game game(scores.load(), isNight());
    flappy::Renderer renderer(assets);
    flappy::Audio audio(assets);
    flappy::Input input;
    std::cout << "Left click: flap | Space / P: pause | F11: fullscreen | Esc: quit\nHighscore: "
              << scorePath << '\n';

    constexpr double step = 1.0 / flappy::config::fps;
    const double frequency = static_cast<double>(SDL_GetPerformanceFrequency());
    auto previous = SDL_GetPerformanceCounter();
    double accumulator = 0;
    while (!input.quitRequested()) {
        const auto frameStart = SDL_GetPerformanceCounter();
        accumulator += std::min(static_cast<double>(frameStart - previous) / frequency, step * 5);
        previous = frameStart;
        input.poll();
        if (input.quitRequested()) break;
        if (input.takeFullscreenToggle()) renderer.toggleFullscreen();
        while (accumulator >= step) {
            const auto before = game.state().scene;
            if (const auto action = input.take()) game.handle(*action);
            for (const auto sound : game.update()) audio.play(sound);
            if (before != flappy::Scene::Over && game.state().scene == flappy::Scene::Over &&
                game.state().highscore > scores.load()) {
                if (!scores.save(game.state().highscore)) std::cerr << "Cannot save highscore: " << scorePath << '\n';
            }
            accumulator -= step;
        }
        renderer.draw(game.state());
        const double elapsed = static_cast<double>(SDL_GetPerformanceCounter() - frameStart) / frequency;
        const double remaining = step - elapsed;
        if (remaining > 0.001) SDL_Delay(static_cast<Uint32>(remaining * 1000));
    }
    return 0;
}
}

// 程序入口，将初始化或运行异常转换为可见错误和非零退出码。
int main() {
    try {
        return run();
    } catch (const std::exception& error) {
        std::cerr << "Flappy Bird: " << error.what() << '\n';
        return 1;
    }
}
