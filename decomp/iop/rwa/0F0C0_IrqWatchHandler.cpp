// rwa 0xF0C0 IrqWatchHandler(int core, Watch *w): the SPU2 IRQ handler for a core's watch (IrqWatchStart). The IRQ
// hit the current point (w->points + w->pos * 12: address, period, flags). For core 1 it first checks that no IRQ was
// dropped (the handler's own count against Spu2Irq's; a mismatch prints a warning). Then the watchers on w's list:
// leading ones of kind 0x100 get their event (+0xC) fired once per flag bit of the point (bit 0 as 0, bit 1 as 1).
// When the point has a period, a running bit (w+8) halves each time (back to 0x80 after reaching 0) and the following
// watchers whose kind has that bit get their event fired (core, pos), up to the first one without it. Then the next point (wrapping at the count) is
// set as the IRQ address and the core's IRQ re-armed. v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;
static constexpr uint32_t g_irqCount1 = 0x21A08, g_irqSeen1 = 0x21A0C, s_droppedIrq = 0x1E6FC;
static constexpr uint32_t g_irqWatchPoints = 0x21AC0; // g_irqWatches + 0xC: each core's points

IOP_DECOMP(rwa, 0xF0C0, IrqWatchHandler)
{
    const uint32_t core = arg(c, 0), w = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    uint32_t node = ld32(c, w);
    auto pos = [&] { return static_cast<int32_t>(static_cast<int8_t>(ld8(c, w + 0xA))); };
    auto point = [&] { return ld32(c, w + 0xC) + pos() * 12; };
    if (core == 1)
    {
        const uint32_t count = ld32(c, mod(c, g_irqCount1));
        const uint32_t seen = ld32(c, mod(c, g_irqSeen1)) + 1;
        st32(c, mod(c, g_irqSeen1), seen);
        if (count != seen)
            // "WARNING: Dropped access IRQ, access IRQ %d, clock access IRQ %d"
            call(c, mod(c, stub::Kprintf), mod(c, s_droppedIrq), count, seen);
    }
    for (; node != w; node = ld32(c, node))
    {
        if (ld32(c, node + 8) != 0x100)
            break;
        if (ld32(c, point() + 8) & 1)
            call(c, mod(c, EventFire), node + 0xC, 0, pos());
        if (ld32(c, point() + 8) & 2)
            call(c, mod(c, EventFire), node + 0xC, 1, pos());
    }
    if (ld32(c, point() + 4) != 0)
    {
        st16(c, w + 8, ld16(c, w + 8) >> 1);
        if (ld16(c, w + 8) == 0)
            st16(c, w + 8, 0x80);
        for (; node != w; node = ld32(c, node))
        {
            if ((ld16(c, w + 8) & ld32(c, node + 8)) == 0)
                break;
            call(c, mod(c, EventFire), node + 0xC, core, pos());
        }
    }
    st8(c, w + 0xA, pos() + 1);
    if (pos() == static_cast<int8_t>(ld8(c, w + 0xB)))
        st8(c, w + 0xA, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetAddr), (core | 0x1F00) & 0xFFFF,
         ld32(c, ld32(c, mod(c, g_irqWatchPoints) + core * 16) + pos() * 12));
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 0);
    call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
