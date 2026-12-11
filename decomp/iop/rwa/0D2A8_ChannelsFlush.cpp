// rwa 0xD2A8 ChannelsFlush(): runs 0xF570, then for each DMA channel not flagged 0x10 waits for its transfer
// (sceSdVoiceTransStatus with 1) and runs 0xEA3C on it; marks the channels busy.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IntrHold = 0xF570, IntrDisable = 0xEA3C;

IOP_DECOMP(rwa, 0xD2A8, ChannelsFlush)
{
    frame(c, 0x18);
    call(c, mod(c, IntrHold));
    for (uint32_t i = 0; i < 2; ++i)
        if ((ld32(c, mod(c, g_channels) + i * chan::size + chan::flags) & 0x10) == 0)
        {
            call(c, mod(c, stub::sceSdVoiceTransStatus), static_cast<uint32_t>(static_cast<int16_t>(i)), 1);
            call(c, mod(c, IntrDisable), i);
        }
    st32(c, mod(c, g_channelsBusy), 1);
}
