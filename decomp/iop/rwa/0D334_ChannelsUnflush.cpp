// rwa 0xD334 ChannelsUnflush(): the other half of ChannelsFlush: for each DMA channel not flagged 0x10 waits for
// its transfer (sceSdVoiceTransStatus with 1) and runs 0xEAB8 on it, then runs 0xF584.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IntrEnable = 0xEAB8, IntrRelease = 0xF584;

IOP_DECOMP(rwa, 0xD334, ChannelsUnflush)
{
    frame(c, 0x18);
    for (uint32_t i = 0; i < 2; ++i)
        if ((ld32(c, mod(c, g_channels) + i * chan::size + chan::flags) & 0x10) == 0)
        {
            call(c, mod(c, stub::sceSdVoiceTransStatus), static_cast<uint32_t>(static_cast<int16_t>(i)), 1);
            call(c, mod(c, IntrEnable), i);
        }
    call(c, mod(c, IntrRelease));
}
