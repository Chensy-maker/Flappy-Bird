#include "flappy/Input.hpp"
#include <SDL.h>
#include <utility>

namespace flappy {
void Input::poll() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quit_ = true;
        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            pending_.clear();
        } else if (event.type == SDL_KEYDOWN && !event.key.repeat) {
            switch (event.key.keysym.sym) {
            case SDLK_ESCAPE: quit_ = true; break;
            case SDLK_F11: fullscreenToggle_ = !fullscreenToggle_; break;
            case SDLK_SPACE:
            case SDLK_p:
            case SDLK_PAUSE: pending_.push_back({ActionType::Pause}); break;
            case SDLK_LEFT: pending_.push_back({ActionType::PreviousColor}); break;
            case SDLK_RIGHT: pending_.push_back({ActionType::NextColor}); break;
            default: break;
            }
        } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            // SDL 已将鼠标坐标换算到游戏画面。忽略画面外的留边。
            const int x = event.button.x;
            const int y = event.button.y;
            if (x >= 0 && x < config::width && y >= 0 && y < config::height) {
                pending_.push_back({ActionType::Click, x, y});
            }
        }
    }
}

bool Input::takeFullscreenToggle() {
    return std::exchange(fullscreenToggle_, false);
}

std::optional<Action> Input::take() {
    if (pending_.empty()) return std::nullopt;
    const auto action = pending_.front();
    pending_.pop_front();
    return action;
}

bool Input::quitRequested() const { return quit_; }
}
