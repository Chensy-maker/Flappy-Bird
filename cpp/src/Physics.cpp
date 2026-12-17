#include "flappy/Physics.hpp"
#include <algorithm>

namespace flappy::physics {
void fall(Bird& bird) {
    bird.velocity = std::min(bird.velocity + config::gravity, config::maxFallSpeed);
    bird.y += bird.velocity;
}

void jump(Bird& bird) {
    bird.velocity = config::jumpVelocity;
}

bool overlaps(Rect a, Rect b) {
    return a.x + a.w > b.x && b.x + b.w > a.x &&
           a.y + a.h > b.y && b.y + b.h > a.y;
}

bool contains(Rect rect, int x, int y) {
    return x >= rect.x && x < rect.x + rect.w && y >= rect.y && y < rect.y + rect.h;
}

bool collided(const Bird& bird, const std::vector<Pipe>& pipes) {
    if (bird.y <= 0 || bird.y + config::birdHeight >= config::groundY) return true;
    const Rect body{config::birdX + 4, bird.y + 2,
                    config::birdWidth - 8, config::birdHeight - 4};
    for (const auto& pipe : pipes) {
        const float top = static_cast<float>(pipe.gapCenter - config::pipeGap / 2);
        const float bottom = static_cast<float>(pipe.gapCenter + config::pipeGap / 2);
        if (overlaps(body, {pipe.x, 0, config::pipeWidth, top}) ||
            overlaps(body, {pipe.x, bottom, config::pipeWidth, config::height})) return true;
    }
    return false;
}

void movePipes(std::vector<Pipe>& pipes) {
    for (auto& pipe : pipes) pipe.x -= config::pipeSpeed;
    pipes.erase(std::remove_if(pipes.begin(), pipes.end(), [](const Pipe& pipe) {
        return pipe.x + config::pipeWidth < -50;
    }), pipes.end());
}

int collectPoints(std::vector<Pipe>& pipes) {
    int points = 0;
    for (auto& pipe : pipes) {
        if (!pipe.scored && pipe.x + config::pipeWidth / 2 < config::birdX + config::birdWidth / 2) {
            pipe.scored = true;
            ++points;
        }
    }
    return points;
}
}
