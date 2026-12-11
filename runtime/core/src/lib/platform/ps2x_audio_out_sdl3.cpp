// ps2x_audio_out_sdl3.cpp (sho patch 5200): ps2x_audio_out.h on SDL3's audio. Only SDL's audio part is started
// (SDL_InitSubSystem(SDL_INIT_AUDIO)), not its video or pads, so nothing else in the game changes. SDL is static (no
// SDL3.dll). The device stream's callback asks for what the sound card needs next; it is filled by the game's function
// in pieces of at most 2048 frames and handed back to SDL, which plays it at the device's own rate.
#include "ps2x_audio_out.h"
#include <SDL3/SDL.h>
#include <atomic>
#include <cstring>
#include <string>

namespace ps2x::platform
{
    namespace
    {
        SDL_AudioStream *g_stream = nullptr;
        std::atomic<AudioPull> g_pull{nullptr};
        bool g_subsystemOn = false;
        std::string g_error;
        std::string g_driver;

        void SDLCALL feed(void *, SDL_AudioStream *stream, int additional, int)
        {
            const AudioPull pull = g_pull.load(std::memory_order_acquire);
            constexpr int kFrameBytes = 2 * static_cast<int>(sizeof(int16_t));
            static int16_t s_buf[2 * 2048];
            int frames = additional / kFrameBytes;
            while (frames > 0)
            {
                const int n = frames > 2048 ? 2048 : frames;
                if (pull)
                    pull(s_buf, static_cast<unsigned int>(n));
                else
                    std::memset(s_buf, 0, static_cast<size_t>(n) * kFrameBytes);
                SDL_PutAudioStreamData(stream, s_buf, n * kFrameBytes);
                frames -= n;
            }
        }
    }

    bool openAudioPull(int rate, unsigned int bufferFrames, AudioPull pull)
    {
        closeAudioPull();
        g_error.clear();
        if (bufferFrames)
            SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, std::to_string(bufferFrames).c_str());
        if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
        {
            g_error = SDL_GetError();
            return false;
        }
        g_subsystemOn = true;
        SDL_AudioSpec spec{};
        spec.format = SDL_AUDIO_S16;
        spec.channels = 2;
        spec.freq = rate;
        g_pull.store(pull, std::memory_order_release);
        g_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, feed, nullptr);
        if (!g_stream)
        {
            g_error = SDL_GetError();
            closeAudioPull();
            return false;
        }
        const char *d = SDL_GetCurrentAudioDriver();
        g_driver = d ? d : "";
        SDL_ResumeAudioStreamDevice(g_stream);
        return true;
    }

    void closeAudioPull()
    {
        if (g_stream)
        {
            SDL_DestroyAudioStream(g_stream); // stops the device and waits for its callback to finish
            g_stream = nullptr;
        }
        g_pull.store(nullptr, std::memory_order_release);
        g_driver.clear();
        if (g_subsystemOn)
        {
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            g_subsystemOn = false;
        }
    }

    bool audioPullOpen() { return g_stream != nullptr; }
    const char *audioPullError() { return g_error.c_str(); }
    const char *audioPullDriver() { return g_driver.c_str(); }
}
