// 0x21BE38 HeapAllocLast(heap, size): takes size (rounded up to 16) from the end of the last free block that is big
// enough (free list at heap->+0xC: next +0, size +4, signed). A block used up entirely leaves the list. Returns the
// address, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21BE38, HeapAllocLast, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), size = (arg(ctx, 1) + 15u) & ~15u;
    uint32_t prev = 0, best = 0, bestPrev = 0;
    for (uint32_t b = g.ld32(heap + 0xC); b != 0; prev = b, b = g.ld32(b))
        if (!(static_cast<int32_t>(g.ld32(b + 4)) < static_cast<int32_t>(size)))
        {
            bestPrev = prev;
            best = b;
        }
    if (best == 0)
        return ret(ctx, 0);
    const uint32_t left = g.ld32(best + 4) - size;
    g.st32(best + 4, left);
    if (left == 0)
    {
        if (bestPrev != 0)
            g.st32(bestPrev, g.ld32(g.ld32(bestPrev)));
        else
            g.st32(heap + 0xC, g.ld32(g.ld32(heap + 0xC)));
    }
    ret(ctx, best + left);
}
