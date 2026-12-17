#include "flappy/Audio.hpp"
#include "flappy/Input.hpp"
#include "flappy/Renderer.hpp"
#include <SDL_image.h>
#include <iostream>
#include <stdexcept>

namespace {
// 使检查在 Debug 与 Release 中保持相同的失败行为。
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

// 向 SDL 队列注入一次按键，repeat 用于模拟系统自动重复。
void key(Uint32 type, SDL_Keycode code, Uint8 repeat = 0) {
    SDL_Event event{};
    event.type = type;
    event.key.keysym.sym = code;
    event.key.repeat = repeat;
    check(SDL_PushEvent(&event) == 1, "push key event");
}

// 模拟快速点击，按下和松开在同一轮事件处理中出现。
void click() {
    SDL_Event event{};
    event.type = SDL_MOUSEBUTTONDOWN;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.x = 300;
    event.button.y = 250;
    check(SDL_PushEvent(&event) == 1, "push mouse down");
    event.type = SDL_MOUSEBUTTONUP;
    check(SDL_PushEvent(&event) == 1, "push mouse up");
}

// 检查快速点击、重复按键和补帧消费行为。
void testInput() {
    flappy::Input input;
    click();
    key(SDL_KEYDOWN, SDLK_SPACE);
    key(SDL_KEYUP, SDLK_SPACE);
    key(SDL_KEYDOWN, SDLK_SPACE, 1);
    input.poll();
    const auto first = input.take();
    check(first && first->type == flappy::ActionType::Click && first->x == 300 && first->y == 250, "fast click retained");
    const auto second = input.take();
    check(second && second->type == flappy::ActionType::Pause, "space pauses");
    check(!input.take(), "ignore key repeat and consume once");
    key(SDL_KEYDOWN, SDLK_ESCAPE);
    input.poll();
    check(input.quitRequested(), "escape exits");
}

// 将渲染截图保存到测试工作目录，便于核对素材组合和实际绘制。
void capture(const char* filename) {
    SDL_Window* window = SDL_GetWindowFromID(1);
    check(window != nullptr, "renderer window");
    auto* renderer = SDL_GetRenderer(window);
    auto* surface = SDL_CreateRGBSurfaceWithFormat(0, flappy::config::width, flappy::config::height, 32, SDL_PIXELFORMAT_RGBA32);
    check(surface != nullptr, "screenshot surface");
    const int read = SDL_RenderReadPixels(renderer, nullptr, surface->format->format, surface->pixels, surface->pitch);
    const int saved = read == 0 ? IMG_SavePNG(surface, filename) : -1;
    SDL_FreeSurface(surface);
    check(read == 0 && saved == 0, "save rendered preview");
}
}

// 使用 SDL 虚拟驱动验证图片、输入和 OGG 解码；无需图形桌面或声卡。
int main(int argc, char** argv) {
    try {
        check(argc == 2 || argc == 3, "assets argument required");
        const bool silent = argc == 3;
        SDL_SetMainReady();
        check(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) == 0, SDL_GetError());
        check((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) != 0, IMG_GetError());
        {
            flappy::Renderer renderer(argv[1]);
            flappy::Audio audio(argv[1]);
            check(audio.available() != silent, "audio availability");
            for (auto sound : {flappy::Sound::Wing, flappy::Sound::Point, flappy::Sound::Hit,
                               flappy::Sound::Die, flappy::Sound::Swoosh}) audio.play(sound);
            flappy::GameState state;
            state.highscore = 12;
            renderer.draw(state);
            if (!silent) capture("preview.png");
            for (auto scene : {flappy::Scene::Ready, flappy::Scene::Playing, flappy::Scene::Over}) {
                state.scene = scene;
                state.night = true;
                state.pipes = {{400, 250}};
                state.score = 12;
                renderer.draw(state);
                if (!silent && scene == flappy::Scene::Playing) capture("preview-game.png");
            }
            state.scene = flappy::Scene::Playing;
            state.paused = true;
            renderer.draw(state);
            testInput();
        }
        bool failed = false;
        try { flappy::Renderer missing("/missing/flappy-assets"); }
        catch (const std::exception&) { failed = true; }
        check(failed, "missing images must fail initialization");
        IMG_Quit();
        SDL_Quit();
        std::cout << "Platform tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        IMG_Quit();
        SDL_Quit();
        return 1;
    }
}
