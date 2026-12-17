#pragma once

#include "Config.hpp"
#include <vector>

namespace flappy {
enum class Scene { Start, Ready, Playing, Over };
enum class Sound { Wing, Point, Hit, Die, Swoosh };
enum class ActionType { Click, Pause, PreviousColor, NextColor };

struct Action {
    ActionType type;
    int x = 0;
    int y = 0;
};

struct Rect {
    float x, y, w, h;
};

// 绘制与点击检测共用同一套按钮坐标。
inline constexpr Rect pauseButton{10, 10, 40, 40};
inline constexpr Rect resumeButton{config::width / 2 - 40, config::height / 2 - 20, 80, 40};

struct Bird {
    float y = config::birdStartY;
    float velocity = 0;
    int frame = 1;
};

struct Pipe {
    float x;
    int gapCenter;
    bool scored = false;
};

struct GameState {
    Scene scene = Scene::Start;
    Bird bird;
    std::vector<Pipe> pipes;
    int score = 0;
    int highscore = 0;
    int countdown = 3;
    int birdColor = 0;
    bool paused = false;
    bool night = false;
    float backgroundOffset = 0;
    float groundOffset = 0;
};
}
