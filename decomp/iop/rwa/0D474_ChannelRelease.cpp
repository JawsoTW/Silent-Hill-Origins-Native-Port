// rwa 0xD474 ChannelRelease(index): runs 0xEAB8 on the DMA channel and clears its held flag (0x10, interrupts off).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IntrEnable = 0xEAB8;

IOP_DECOMP(rwa, 0xD474, ChannelRelease)
{
    const uint32_t index = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, IntrEnable), index);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t ch = mod(c, g_channels) + index * chan::size;
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~0x10u);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
