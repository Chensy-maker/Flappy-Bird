#pragma once

namespace flappy::config {
inline constexpr int width = 800;
inline constexpr int height = 600;
inline constexpr int fps = 60;
inline constexpr int groundHeight = 112;
inline constexpr int groundY = height - groundHeight;
inline constexpr int birdX = 150;
inline constexpr int birdWidth = 34;
inline constexpr int birdHeight = 24;
inline constexpr float birdStartY = 300.0f;
// 速度和加速度均以一次 1/60 秒逻辑更新为单位。
inline constexpr float jumpVelocity = -9.0f;
inline constexpr float gravity = 0.5f;
inline constexpr float maxFallSpeed = 10.0f;
inline constexpr int pipeWidth = 52;
inline constexpr int pipeGap = 150;
inline constexpr int pipeMinHeight = 100;
inline constexpr int pipeHeadHeight = 26;
inline constexpr int pipeInterval = 90;
inline constexpr float pipeSpeed = 2.0f;
inline constexpr float backgroundSpeed = 0.5f;
inline constexpr float groundSpeed = 2.0f;
inline constexpr float pauseScrollFactor = 0.3f;
}
