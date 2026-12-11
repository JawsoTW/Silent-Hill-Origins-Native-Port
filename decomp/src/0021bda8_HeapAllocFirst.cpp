// 0x21BDA8 HeapAllocFirst(heap, size): takes size (rounded up to 16) from the start of the first free block that is
// big enough (free list at heap->+0xC: next +0, size +4, signed); the rest of the block stays on the list in its
// place. Returns the address, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21BDA8, HeapAllocFirst, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), size = (arg(ctx, 1) + 15u) & ~15u;
    uint32_t prev = 0, b = g.ld32(heap + 0xC);
    while (b != 0 && static_cast<int32_t>(g.ld32(b + 4)) < static_cast<int32_t>(size))
    {
        prev = b;
        b = g.ld32(b);
    }
    if (b == 0)
        return ret(ctx, 0);
    const int32_t left = static_cast<int32_t>(g.ld32(b + 4) - size);
    const uint32_t rest = b + size;
    uint32_t link;
    if (left > 0)
    {
        g.st32(rest + 4, static_cast<uint32_t>(left));
        g.st32(rest, g.ld32(b));
        link = rest;
    }
    else
        link = g.ld32(b);
    g.st32(prev != 0 ? prev : heap + 0xC, link);
    ret(ctx, b);
}
