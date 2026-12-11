// rwa 0x11B08 void LoopAddrsApply(): waits 0x11C us, then with interrupts off (state kept at 0x27608) sets every
// voice's pending loop address (g_pendingLoopAddr, nonzero only) with sceSdSetAddr(i | 0x2140) and clears the table.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_pendingLoopAddr = 0x27548, g_loopIntrState = 0x27608;

IOP_DECOMP(rwa, 0x11B08, LoopAddrsApply)
{
    frame(c, 0x20);
    call(c, mod(c, stub::DelayThread), 0x11C);
    call(c, mod(c, stub::CpuSuspendIntr), mod(c, g_loopIntrState));
    for (uint32_t i = 0; i < 0x30; i++)
    {
        const uint32_t p = mod(c, g_pendingLoopAddr) + (i << 2);
        if (ld32(c, p) != 0)
            call(c, mod(c, stub::sceSdSetAddr), (i | 0x2140) & 0xFFFF, ld32(c, p));
        st32(c, p, 0);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, mod(c, g_loopIntrState)));
}
