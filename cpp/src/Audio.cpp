#include "flappy/Audio.hpp"
#include <SDL.h>
#include <iostream>

namespace flappy {
Audio::Audio(const std::filesystem::path& assets) {
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        std::cerr << "Audio disabled: " << SDL_GetError() << '\n';
        return;
    }
    if ((Mix_Init(MIX_INIT_OGG) & MIX_INIT_OGG) == 0) {
        std::cerr << "OGG audio unavailable: " << Mix_GetError() << '\n';
        return;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) != 0) {
        std::cerr << "Audio disabled: " << Mix_GetError() << '\n';
        return;
    }
    deviceOpen_ = true;
    Mix_AllocateChannels(16);
    const std::array<const char*, 5> names{
        "sfx_wing.ogg", "sfx_point.ogg", "sfx_hit.ogg", "sfx_die.ogg", "sfx_swooshing.ogg"
    };
    available_ = true;
    for (std::size_t i = 0; i < names.size(); ++i) {
        const auto path = assets / "sounds" / names[i];
        chunks_[i].reset(Mix_LoadWAV(path.string().c_str()));
        if (!chunks_[i]) {
            available_ = false;
            std::cerr << "Cannot load " << path << ": " << Mix_GetError() << '\n';
        }
    }
}

Audio::~Audio() {
    if (deviceOpen_) Mix_HaltChannel(-1);
    for (auto& chunk : chunks_) chunk.reset();
    if (deviceOpen_) Mix_CloseAudio();
    Mix_Quit();
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

void Audio::play(Sound sound) const {
    const auto index = static_cast<std::size_t>(sound);
    if (deviceOpen_ && index < chunks_.size() && chunks_[index]) {
        Mix_PlayChannel(-1, chunks_[index].get(), 0);
    }
}

bool Audio::available() const { return available_; }
}
