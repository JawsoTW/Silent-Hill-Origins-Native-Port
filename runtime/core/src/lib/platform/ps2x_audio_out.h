// ps2x_audio_out.h (sho patch 5200): the game's sound output on its own, apart from the rest of the platform layer
// (ps2x_platform.h, 4841). The sound card asks for samples ("pull"): the function given here is called on the sound
// card's own thread with a buffer to fill (frames x 2 channels, signed 16-bit, interleaved L/R). Only the sound part of
// the platform starts, so the game's window, keys and pads stay where they are until the raylib-to-SDL3 swap.
#pragma once
#include <cstddef>
#include <cstdint>

namespace ps2x::platform
{
    using AudioPull = void (*)(int16_t *out, unsigned int frames);

    // opens the default output at `rate` Hz, 2 channels; false (and why) when there is no sound output
    bool openAudioPull(int rate, unsigned int bufferFrames, AudioPull pull);
    void closeAudioPull();
    bool audioPullOpen();
    const char *audioPullError(); // why openAudioPull failed, in the platform's words
    const char *audioPullDriver(); // the sound driver in use ("wasapi", "pulseaudio", ...), "" when closed
}
