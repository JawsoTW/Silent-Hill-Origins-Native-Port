// rwa 0xF050 IrqWatchStop(int core): turns the core's SPU2 IRQ off, clears its handler in g_irqInfo and marks it not
// watching. v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_irqInfo = 0x21AA4, g_irqWatching = 0x21AD4;

IOP_DECOMP(rwa, 0xF050, IrqWatchStop)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_irqInfo) + core * 8, 0);
    st32(c, mod(c, g_irqInfo) + core * 8 + 4, 0);
    st32(c, mod(c, g_irqWatching) + core * 4, 0);
}
