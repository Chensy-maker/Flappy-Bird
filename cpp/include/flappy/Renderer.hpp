#pragma once

#include "GameState.hpp"
#include <SDL.h>
#include <array>
#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>

namespace flappy {
class Renderer {
public:
    // 创建窗口和渲染器并加载贴图；关键资源缺失时抛出异常。
    explicit Renderer(const std::filesystem::path& assets);
    // 释放贴图后再销毁渲染器和窗口。
    ~Renderer() = default;
    // 在当前显示器的全屏和窗口模式间切换，失败时记录 SDL 错误。
    void toggleFullscreen();
    // 按只读游戏状态绘制完整画面，包含暂停遮罩和分数面板。
    void draw(const GameState& state) const;

private:
    using Texture = std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)>;
    // 按文件名获取容器持有的贴图，不转移所有权。
    SDL_Texture* texture(const std::string& name) const;
    // 将指定贴图绘制到目标矩形；source 为空时使用整张图片。
    void copy(SDL_Texture* image, SDL_Rect destination, const SDL_Rect* source = nullptr) const;
    // 以图片原始尺寸在指定中心点绘制。
    void centered(const std::string& name, int x, int y) const;
    // 横向平铺背景或地面，裁去超出窗口的部分。
    void tiled(const std::string& name, float offset, int y) const;
    // 绘制一组管道，上下管道分别拉伸管身以保持端口比例。
    void pipe(const Pipe& pipe) const;
    // 用数字贴图显示非负分数；right 为 true 时以 x 作为右边界。
    void number(int value, int x, int y, bool large, bool right = false) const;
    // 绘制当前场景的提示、按钮和分数信息。
    void interface(const GameState& state) const;

    std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window_{nullptr, SDL_DestroyWindow};
    std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer_{nullptr, SDL_DestroyRenderer};
    std::unordered_map<std::string, Texture> textures_;
    std::array<SDL_Texture*, 10> digits_{};
    std::array<SDL_Texture*, 10> largeDigits_{};
};
}
