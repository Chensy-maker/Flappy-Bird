#pragma once

#include "GameState.hpp"

namespace flappy::physics {
// 对小鸟应用一帧重力，并限制最大下落速度。
void fall(Bird& bird);
// 将竖直速度设置为固定的起跳速度。
void jump(Bird& bird);
// 判断两个矩形是否重叠；仅边缘相接不算重叠。
bool overlaps(Rect a, Rect b);
// 判断点是否位于矩形内部，供按钮点击使用。
bool contains(Rect rect, int x, int y);
// 检查屏幕上下边界及管道碰撞；小鸟碰撞框略小于贴图矩形。
bool collided(const Bird& bird, const std::vector<Pipe>& pipes);
// 移动管道并移除离开屏幕的对象。
void movePipes(std::vector<Pipe>& pipes);
// 标记刚通过的管道，返回本帧新增分数，保证每组只计一次。
int collectPoints(std::vector<Pipe>& pipes);
}
