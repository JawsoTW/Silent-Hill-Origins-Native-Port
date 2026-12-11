// rwa 0xCD14 ChannelsClose(): removes the channel tick, closes both SPU2 transfer interrupts (0xEB40), runs 0xEE2C
// and closes both DMA channels.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t TickRemove = 0xF2E8, IntrClose = 0xEB40, IntrStop = 0xEE2C;

IOP_DECOMP(rwa, 0xCD14, ChannelsClose)
{
    frame(c, 0x20);
    call(c, mod(c, TickRemove), mod(c, g_channelTick));
    call(c, mod(c, IntrClose), 0);
    call(c, mod(c, IntrClose), 1);
    call(c, mod(c, IntrStop));
    for (uint32_t i = 0; i < 2; ++i)
        ChannelClose(c, mod(c, g_channels) + i * chan::size);
}
