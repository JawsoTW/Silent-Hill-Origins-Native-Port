// rwa 0xA348 int VoiceThread(): sets g_voiceThreadRun and, while it stays set, waits on g_voiceSema and updates
// each of the 48 voices whose active byte is set (0xBFB4). Returns 1 once something clears the flag.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t VoiceUpdate = 0xBFB4;

IOP_DECOMP(rwa, 0xA348, VoiceThread)
{
    frame(c, 0x18);
    st32(c, mod(c, g_voiceThreadRun), 1);
    while (ld32(c, mod(c, g_voiceThreadRun)) != 0)
    {
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_voiceSema)));
        for (uint32_t i = 0; i < kVoiceCount; ++i)
            if (ld8(c, mod(c, g_voiceActive) + i) != 0)
                call(c, mod(c, VoiceUpdate), mod(c, g_voices) + i * kVoiceSize);
    }
    ret(c, 1);
}
