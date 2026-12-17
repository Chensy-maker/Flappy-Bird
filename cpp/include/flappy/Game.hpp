#pragma once

#include "GameState.hpp"
#include <cstdint>
#include <random>

namespace flappy {
class Game {
public:
    // 创建游戏；显式种子可用于复现管道布局，night 由调用方按本地时间确定。
    explicit Game(int highscore, bool night, std::uint32_t seed = std::random_device{}());
    // 按事件顺序处理一次输入；鼠标跳跃仍在本帧物理更新之后生效。
    void handle(const Action& action);
    // 推进一次 1/60 秒逻辑更新，返回本帧及输入触发的音效。
    std::vector<Sound> update();
    // 提供只读状态给渲染和存档模块。
    const GameState& state() const;

private:
    // 重置单局数据并切换到菜单或准备场景，保留角色选择和最高分。
    void reset(Scene scene);
    // 按倍率滚动背景与地面。
    void scroll(float factor);
    // 每 interval 帧切换一次翅膀贴图。
    void animate(int interval);
    // 更新菜单或准备界面的小鸟浮动效果。
    void hover();
    // 在合法高度范围内生成一组管道。
    void spawnPipe();

    GameState state_;
    std::mt19937 random_;
    std::vector<Sound> sounds_;
    bool jumpPending_ = false;
    int pipeTimer_ = 0;
    int readyTimer_ = 0;
    int animationTimer_ = 0;
    float hoverPhase_ = 0;
};
}
