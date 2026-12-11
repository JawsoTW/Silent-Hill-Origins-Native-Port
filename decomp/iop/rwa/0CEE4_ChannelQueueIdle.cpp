// rwa 0xCEE4 ChannelQueueIdle(index): a channel's DMA queue went idle. Under the channel's wait semaphore (taken
// when a transfer is waited for), it clears busy flag 4; a channel flagged 1 but not 2 drops flag 1 and, when it
// has a pending request (0x44), runs it (0xD230 with 0x68).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChannelRun = 0xD230;

IOP_DECOMP(rwa, 0xCEE4, ChannelQueueIdle)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size;
    frame(c, 0x18);
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, ch + chan::waitSema))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, ch + chan::waitSema));
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~4u);
    if ((ld32(c, ch + chan::flags) & 1) != 0 && (ld32(c, ch + chan::flags) & 2) == 0)
    {
        st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~1u);
        if (ld32(c, ch + 0x44) != 0)
            call(c, mod(c, ChannelRun), ch, ld32(c, ch + 0x68));
    }
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::waitSema));
}
