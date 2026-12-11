// rwa 0xCA64 int ChannelsOpen(): sets up the channel tick (period 0x100, calls ChannelTick 0xCFDC) and both DMA
// channels, then the SPU2 transfer interrupts (0xE9C8 for 0 and 1, 0xEC54), 0xEF68 (0, 0x1E698, 2) and registers the
// tick (0xF33C). Returns 1; on a failure what was set up is undone (interrupts by 0xEB40, channels closed) and 0
// is returned.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChannelInit = 0xC930, ChannelTick = 0xCFDC, IntrOpen = 0xE9C8, IntrClose = 0xEB40,
                          IntrStart = 0xEC54, IntrSetup = 0xEF68, TickAdd = 0xF33C;
static constexpr uint32_t s_intrTable = 0x1E698;

IOP_DECOMP(rwa, 0xCA64, ChannelsOpen)
{
    frame(c, 0x20);
    const uint32_t tick = mod(c, g_channelTick);
    st32(c, tick + 0x14, 0);
    st32(c, tick + 8, 0x100);
    st32(c, tick + 0xC, event::kCall);
    st32(c, tick + 0x10, mod(c, ChannelTick));
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (call(c, mod(c, ChannelInit), mod(c, g_channels) + i * chan::size, mod(c, s_channelConfig) + i * 8, i) != 0)
            continue;
        for (uint32_t j = i; j-- != 0;) // the channels already set up, newest first
            ChannelClose(c, mod(c, g_channels) + j * chan::size);
        ret(c, 0);
        return;
    }
    bool ok = false;
    if (call(c, mod(c, IntrOpen), 0) != 0)
    {
        if (call(c, mod(c, IntrOpen), 1) != 0)
        {
            if (call(c, mod(c, IntrStart)) != 0)
                ok = true;
            else
                call(c, mod(c, IntrClose), 1);
        }
        if (!ok)
            call(c, mod(c, IntrClose), 0);
    }
    if (ok)
    {
        call(c, mod(c, IntrSetup), 0, mod(c, s_intrTable), 2);
        call(c, mod(c, TickAdd), 0, mod(c, g_channelTick));
        st32(c, mod(c, g_channelsBusy), 0);
        ret(c, 1);
        return;
    }
    for (uint32_t i = 0; i < 2; ++i)
        ChannelClose(c, mod(c, g_channels) + i * chan::size);
    ret(c, 0);
}
