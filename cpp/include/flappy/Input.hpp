#pragma once

#include "GameState.hpp"
#include <deque>
#include <optional>

namespace flappy {
class Input {
public:
    // 收集窗口事件，忽略键盘自动重复，保留快速按下再松开的动作。
    void poll();
    // 取出本轮的全屏切换请求。
    bool takeFullscreenToggle();
    // 每次逻辑更新最多取出一个动作，按队列顺序消费且不在补帧时重复使用。
    std::optional<Action> take();
    // 返回窗口关闭或 Esc 触发的退出状态。
    bool quitRequested() const;

private:
    std::deque<Action> pending_;
    bool fullscreenToggle_ = false;
    bool quit_ = false;
};
}
