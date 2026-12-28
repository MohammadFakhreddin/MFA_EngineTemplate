#pragma once

#include <SDL_mixer.h>

#include <memory>
#include <unordered_map>
#include <string>

namespace mfa
{
    class SoundSystem
    {
    public:

        // Opens the audio device (44.1 kHz stereo) through SDL2_mixer. Keep the returned object alive while sounds play.
        static std::unique_ptr<SoundSystem> Init();

        explicit SoundSystem();

        ~SoundSystem();

        Mix_Chunk * AddChunk(std::string const & path, std::string const & name);

        Mix_Music * AddMusic(std::string const & path, std::string const & name);

        Mix_Chunk * GetChunk(std::string const & name);

        Mix_Music * GetMusic(std::string const & name);

        inline static SoundSystem * Instance = nullptr;

    private:

        std::unordered_map<std::string, Mix_Chunk *> _chunkMap{};
        std::unordered_map<std::string, Mix_Music *> _musicMap{};

    };
}