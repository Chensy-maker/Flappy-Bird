#include "flappy/Renderer.hpp"
#include <SDL_image.h>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace flappy {
namespace {
// 查询贴图原始尺寸，所有传入贴图均在初始化阶段完成有效性检查。
SDL_Point sizeOf(SDL_Texture* texture) {
    SDL_Point size{};
    SDL_QueryTexture(texture, nullptr, nullptr, &size.x, &size.y);
    return size;
}

// 将逻辑矩形转换为 SDL 整数绘制区域。
SDL_Rect toSDL(Rect rect) {
    return {static_cast<int>(rect.x), static_cast<int>(rect.y),
            static_cast<int>(rect.w), static_cast<int>(rect.h)};
}
}

Renderer::Renderer(const std::filesystem::path& assets) {
    window_.reset(SDL_CreateWindow("Flappy Bird | C++", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, config::width, config::height, SDL_WINDOW_RESIZABLE));
    if (!window_) throw std::runtime_error(SDL_GetError());
    renderer_.reset(SDL_CreateRenderer(window_.get(), -1, SDL_RENDERER_ACCELERATED));
    if (!renderer_) renderer_.reset(SDL_CreateRenderer(window_.get(), -1, SDL_RENDERER_SOFTWARE));
    if (!renderer_) throw std::runtime_error(SDL_GetError());
    if (SDL_RenderSetLogicalSize(renderer_.get(), config::width, config::height) != 0) {
        throw std::runtime_error(SDL_GetError());
    }

    // 只加载实际使用的图片，贴图由容器统一持有。
    std::vector<std::string> names{
        "bg_day", "bg_night", "land", "pipe_up", "pipe_down", "title", "text_ready",
        "text_game_over", "tutorial", "button_pause", "button_resume", "button_score", "score_panel", "new"
    };
    for (int color = 0; color < 3; ++color) {
        for (int frame = 0; frame < 3; ++frame) {
            names.push_back("bird" + std::to_string(color) + "_" + std::to_string(frame));
        }
    }
    for (int i = 0; i < 10; ++i) {
        names.push_back("number_score_0" + std::to_string(i));
        names.push_back("font_0" + std::to_string(48 + i));
    }
    for (const auto& name : names) {
        const auto path = assets / "images" / (name + ".png");
        Texture image(IMG_LoadTexture(renderer_.get(), path.string().c_str()), SDL_DestroyTexture);
        if (!image) throw std::runtime_error("Cannot load " + path.string() + ": " + IMG_GetError());
        const auto size = sizeOf(image.get());
        if (size.x <= 0 || size.y <= 0) throw std::runtime_error("Invalid image size: " + path.string());
        textures_.emplace(name, std::move(image));
    }
    for (int i = 0; i < 10; ++i) {
        digits_[i] = texture("number_score_0" + std::to_string(i));
        largeDigits_[i] = texture("font_0" + std::to_string(48 + i));
    }
}

void Renderer::toggleFullscreen() {
    const bool fullscreen = (SDL_GetWindowFlags(window_.get()) & SDL_WINDOW_FULLSCREEN) != 0;
    const Uint32 mode = fullscreen ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP;
    if (SDL_SetWindowFullscreen(window_.get(), mode) != 0) {
        SDL_LogWarn(SDL_LOG_CATEGORY_VIDEO, "Cannot switch fullscreen: %s", SDL_GetError());
    }
}

SDL_Texture* Renderer::texture(const std::string& name) const {
    return textures_.at(name).get();
}

void Renderer::copy(SDL_Texture* image, SDL_Rect destination, const SDL_Rect* source) const {
    SDL_RenderCopy(renderer_.get(), image, source, &destination);
}

void Renderer::centered(const std::string& name, int x, int y) const {
    auto* image = texture(name);
    const auto size = sizeOf(image);
    copy(image, {x - size.x / 2, y - size.y / 2, size.x, size.y});
}

void Renderer::tiled(const std::string& name, float offset, int y) const {
    auto* image = texture(name);
    const auto size = sizeOf(image);
    const int start = static_cast<int>(offset) % size.x;
    for (int x = start; x < config::width; x += size.x) {
        const int width = std::min(size.x, config::width - x);
        const SDL_Rect source{0, 0, width, size.y};
        copy(image, {x, y, width, size.y}, &source);
    }
}

void Renderer::pipe(const Pipe& pipe) const {
    const int x = static_cast<int>(pipe.x);
    const int top = pipe.gapCenter - config::pipeGap / 2;
    const int bottom = pipe.gapCenter + config::pipeGap / 2;
    constexpr int head = config::pipeHeadHeight;
    auto* upper = texture("pipe_down");
    auto* lower = texture("pipe_up");
    const auto upperSize = sizeOf(upper);
    const auto lowerSize = sizeOf(lower);
    // 素材 pipe_down 的端口在底部，pipe_up 的端口在顶部，无需旋转整张图片。
    const SDL_Rect upperBody{0, 0, upperSize.x, upperSize.y - head};
    const SDL_Rect upperHead{0, upperSize.y - head, upperSize.x, head};
    const SDL_Rect lowerHead{0, 0, lowerSize.x, head};
    const SDL_Rect lowerBody{0, head, lowerSize.x, lowerSize.y - head};
    copy(upper, {x, 0, config::pipeWidth, top - head}, &upperBody);
    copy(upper, {x, top - head, config::pipeWidth, head}, &upperHead);
    copy(lower, {x, bottom, config::pipeWidth, head}, &lowerHead);
    copy(lower, {x, bottom + head, config::pipeWidth, config::groundY - bottom - head}, &lowerBody);
}

void Renderer::number(int value, int x, int y, bool large, bool right) const {
    const auto& digits = large ? largeDigits_ : digits_;
    const auto size = sizeOf(digits[0]);
    const auto text = std::to_string(std::max(0, value));
    const int totalWidth = static_cast<int>(text.size()) * size.x;
    int left = x - (right ? totalWidth : totalWidth / 2);
    for (const char digit : text) {
        copy(digits[digit - '0'], {left, y - size.y / 2, size.x, size.y});
        left += size.x;
    }
}

void Renderer::interface(const GameState& state) const {
    constexpr int cx = config::width / 2;
    const float time = static_cast<float>(SDL_GetTicks()) * 0.003f;
    const int bob = static_cast<int>(std::sin(time) * 8);
    switch (state.scene) {
    case Scene::Start:
        centered("title", cx, config::height / 3 + bob);
        if (state.highscore > 0) number(state.highscore, cx, config::height / 2 - 10, false);
        centered("button_score", cx, config::height / 2 + 40 + bob / 2);
        break;
    case Scene::Ready:
        centered("text_ready", cx, config::height / 4);
        number(state.countdown, cx, config::height / 4 + 70, false);
        centered("tutorial", cx, config::height / 4 + 145 + bob);
        number(state.score, cx, 55, true);
        break;
    case Scene::Playing:
        number(state.score, cx, 55, true);
        copy(texture("button_pause"), toSDL(pauseButton));
        if (state.paused) {
            SDL_SetRenderDrawBlendMode(renderer_.get(), SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer_.get(), 0, 0, 0, 128);
            SDL_RenderFillRect(renderer_.get(), nullptr);
            SDL_SetRenderDrawBlendMode(renderer_.get(), SDL_BLENDMODE_NONE);
            copy(texture("button_resume"), toSDL(resumeButton));
        }
        break;
    case Scene::Over: {
        centered("text_game_over", cx, config::height / 3);
        const auto size = sizeOf(texture("score_panel"));
        copy(texture("score_panel"), {cx - size.x / 2, config::height / 3 + 40, size.x, size.y});
        const int right = cx + size.x / 2 - 25;
        const int scoreY = config::height / 3 + 40 + size.y / 2 - 20;
        number(state.score, right, scoreY, false, true);
        number(state.highscore, right, scoreY + 50, false, true);
        if (state.score > 0 && state.score >= state.highscore) {
            const int digitWidth = sizeOf(digits_[0]).x;
            const int scoreWidth = static_cast<int>(std::to_string(state.score).size()) * digitWidth;
            centered("new", right - scoreWidth - 22, scoreY);
        }
        break;
    }
    }
}

void Renderer::draw(const GameState& state) const {
    SDL_SetRenderDrawColor(renderer_.get(), 0, 0, 0, 255);
    SDL_RenderClear(renderer_.get());
    tiled(state.night ? "bg_night" : "bg_day", state.backgroundOffset, 0);
    for (const auto& item : state.pipes) pipe(item);
    tiled("land", state.groundOffset, config::groundY);
    const auto name = "bird" + std::to_string(state.birdColor) + "_" + std::to_string(state.bird.frame);
    copy(texture(name), {config::birdX, static_cast<int>(state.bird.y), config::birdWidth, config::birdHeight});
    interface(state);
    SDL_RenderPresent(renderer_.get());
}
}
