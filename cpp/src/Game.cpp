#include "flappy/Game.hpp"
#include "flappy/Physics.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

namespace flappy {
Game::Game(int highscore, bool night, std::uint32_t seed) : random_(seed) {
    state_.highscore = std::max(0, highscore);
    state_.night = night;
}

const GameState& Game::state() const { return state_; }

void Game::reset(Scene scene) {
    state_.scene = scene;
    state_.bird = Bird{};
    state_.pipes.clear();
    state_.score = 0;
    state_.countdown = 3;
    state_.paused = false;
    jumpPending_ = false;
    pipeTimer_ = 0;
    readyTimer_ = 0;
    animationTimer_ = 0;
    hoverPhase_ = 0;
}

void Game::handle(const Action& action) {
    if (state_.scene == Scene::Start) {
        if (action.type == ActionType::PreviousColor || action.type == ActionType::NextColor) {
            state_.birdColor = (state_.birdColor + (action.type == ActionType::NextColor ? 1 : 2)) % 3;
            sounds_.push_back(Sound::Swoosh);
        } else if (action.type == ActionType::Click) {
            reset(Scene::Ready);
            sounds_.push_back(Sound::Swoosh);
        }
    } else if (state_.scene == Scene::Ready) {
        if (action.type == ActionType::Click) {
            state_.scene = Scene::Playing;
            state_.countdown = 0;
            sounds_.push_back(Sound::Swoosh);
        }
    } else if (state_.scene == Scene::Playing) {
        if (action.type == ActionType::Pause) {
            state_.paused = !state_.paused;
            jumpPending_ = false;
        } else if (action.type == ActionType::Click) {
            if (state_.paused) {
                if (physics::contains(resumeButton, action.x, action.y)) state_.paused = false;
            } else if (physics::contains(pauseButton, action.x, action.y)) {
                state_.paused = true;
                jumpPending_ = false;
            } else {
                jumpPending_ = true;
            }
        }
    } else if (action.type == ActionType::Click) {
        reset(Scene::Start);
        sounds_.push_back(Sound::Swoosh);
    }
}

void Game::scroll(float factor) {
    // 定期环绕，避免长期运行后浮点偏移丢失精度；周期是两种贴图宽度的公倍数。
    state_.backgroundOffset = std::fmod(state_.backgroundOffset - config::backgroundSpeed * factor, 2016.0f);
    state_.groundOffset = std::fmod(state_.groundOffset - config::groundSpeed * factor, 2016.0f);
}

void Game::animate(int interval) {
    if (++animationTimer_ >= interval) {
        animationTimer_ = 0;
        state_.bird.frame = (state_.bird.frame + 1) % 3;
    }
}

void Game::hover() {
    hoverPhase_ = std::fmod(hoverPhase_ + 0.05f, 6.2831853f);
    state_.bird.y = config::birdStartY + std::sin(hoverPhase_) * 5.0f;
    animate(8);
}

void Game::spawnPipe() {
    constexpr int low = config::pipeMinHeight + config::pipeGap / 2;
    constexpr int high = config::groundY - config::pipeMinHeight - config::pipeGap / 2;
    std::uniform_int_distribution<int> height(low, high);
    state_.pipes.push_back({static_cast<float>(config::width), height(random_), false});
}

std::vector<Sound> Game::update() {
    switch (state_.scene) {
    case Scene::Start:
        scroll(1);
        hover();
        break;
    case Scene::Ready:
        scroll(1);
        hover();
        ++readyTimer_;
        state_.countdown = std::max(1, 3 - readyTimer_ / config::fps);
        if (readyTimer_ >= config::fps * 3) {
            state_.countdown = 0;
            state_.scene = Scene::Playing;
        }
        break;
    case Scene::Playing:
        scroll(state_.paused ? config::pauseScrollFactor : 1.0f);
        if (!state_.paused) {
            animate(5);
            physics::fall(state_.bird);
            if (++pipeTimer_ >= config::pipeInterval) {
                pipeTimer_ = 0;
                spawnPipe();
            }
            physics::movePipes(state_.pipes);
            if (physics::collided(state_.bird, state_.pipes)) {
                state_.scene = Scene::Over;
                state_.highscore = std::max(state_.highscore, state_.score);
                sounds_.push_back(Sound::Hit);
                sounds_.push_back(Sound::Die);
            } else {
                const int points = physics::collectPoints(state_.pipes);
                state_.score += std::min(points, std::numeric_limits<int>::max() - state_.score);
                if (points > 0) sounds_.push_back(Sound::Point);
                if (jumpPending_) {
                    physics::jump(state_.bird);
                    sounds_.push_back(Sound::Wing);
                }
            }
        }
        break;
    case Scene::Over:
        scroll(0.5f);
        physics::fall(state_.bird);
        state_.bird.y = std::min(state_.bird.y, static_cast<float>(config::groundY - config::birdHeight));
        break;
    }
    jumpPending_ = false;
    return std::exchange(sounds_, {});
}
}
