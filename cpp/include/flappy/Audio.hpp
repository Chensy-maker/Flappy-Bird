#pragma once

#include "GameState.hpp"
#include <SDL_mixer.h>
#include <array>
#include <filesystem>
#include <memory>

namespace flappy {
class Audio {
public:
    // 尝试初始化设备并加载五种音效；不可用时报告原因并保持静音。
    explicit Audio(const std::filesystem::path& assets);
    // 停止播放，释放音效，再关闭设备和解码器。
    ~Audio();
    // 在空闲声道播放指定音效，静音模式下不做操作。
    void play(Sound sound) const;
    // 返回音频设备和全部音效是否就绪。
    bool available() const;

    // 音频设备为独占资源，不允许复制。
    Audio(const Audio&) = delete;
    // 禁止复制赋值，避免重复关闭设备。
    Audio& operator=(const Audio&) = delete;

private:
    using Chunk = std::unique_ptr<Mix_Chunk, decltype(&Mix_FreeChunk)>;
    std::array<Chunk, 5> chunks_{{
        {nullptr, Mix_FreeChunk}, {nullptr, Mix_FreeChunk}, {nullptr, Mix_FreeChunk},
        {nullptr, Mix_FreeChunk}, {nullptr, Mix_FreeChunk}
    }};
    bool deviceOpen_ = false;
    bool available_ = false;
};
}
