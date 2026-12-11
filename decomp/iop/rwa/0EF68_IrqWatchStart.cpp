// rwa 0xEF68 IrqWatchStart(int core, Point *points, int count): makes the core's SPU2 IRQ walk a list of `count`
// addresses (12 bytes each, address first). The core's watch (g_irqWatches + core * 16: an empty list, position +0xA,
// count +0xB, points +0xC) becomes the argument of its handler IrqWatchHandler in g_irqInfo, the IRQ address is set to
// the first point and the core's IRQ turned on; the core counts as watching (g_irqWatching = 1). v0 is
// CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IrqWatchHandler = 0xF0C0;
static constexpr uint32_t g_irqInfo = 0x21AA4, g_irqWatches = 0x21AB4, g_irqWatching = 0x21AD4;

IOP_DECOMP(rwa, 0xEF68, IrqWatchStart)
{
    const uint32_t core = arg(c, 0), points = arg(c, 1), count = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    const uint32_t w = mod(c, g_irqWatches) + core * 16, info = mod(c, g_irqInfo) + core * 8;
    st32(c, w, w);
    st32(c, w + 4, w);
    const uint32_t fn = mod(c, IrqWatchHandler);
    if (fn == 0) // never: the handler's address is not 0
    {
        st32(c, info, 0);
        st32(c, info + 4, 0);
    }
    else
    {
        st32(c, info, fn);
        st32(c, info + 4, w);
    }
    st16(c, w + 8, 0);
    st32(c, w + 0xC, points);
    st8(c, w + 0xB, count);
    st8(c, w + 0xA, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const int32_t pos = static_cast<int8_t>(ld8(c, w + 0xA));
    call(c, mod(c, stub::sceSdSetAddr), (core | 0x1F00) & 0xFFFF, ld32(c, ld32(c, w + 0xC) + pos * 12));
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_irqWatching) + core * 4, 1);
}
