// rwa 0xD3B8 ChannelHold(index): flags the DMA channel as held (0x10, interrupts off), sleeps in steps of 5534 us
// until it has neither a pending nor a running queue, then runs 0xEA3C on it.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IntrDisable = 0xEA3C;

IOP_DECOMP(rwa, 0xD3B8, ChannelHold)
{
    const uint32_t index = arg(c, 0);
    const uint32_t f = frame(c, 0x30);
    const uint32_t ch = mod(c, g_channels) + index * chan::size;
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) | 0x10);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
    while (ld32(c, ch + 0x44) != 0 || ld32(c, ch + 0x40) != 0)
        call(c, mod(c, stub::DelayThread), 0x159E);
    call(c, mod(c, IntrDisable), index);
}
