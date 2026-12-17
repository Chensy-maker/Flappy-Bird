#include "flappy/Input.hpp"
#include <SDL.h>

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
            case SDLK_SPACE:
            case SDLK_p:
            case SDLK_PAUSE: pending_.push_back({ActionType::Pause}); break;
            case SDLK_LEFT: pending_.push_back({ActionType::PreviousColor}); break;
            case SDLK_RIGHT: pending_.push_back({ActionType::NextColor}); break;
            default: break;
            }
        } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            pending_.push_back({ActionType::Click, event.button.x, event.button.y});
        }
    }
}

std::optional<Action> Input::take() {
    if (pending_.empty()) return std::nullopt;
    const auto action = pending_.front();
    pending_.pop_front();
    return action;
}

bool Input::quitRequested() const { return quit_; }
}
