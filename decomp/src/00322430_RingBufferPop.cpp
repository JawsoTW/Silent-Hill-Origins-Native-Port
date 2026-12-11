// 0x322430 RingBufferPop (ring): takes one entry off a ring buffer {u32 size, u32 count, u32 read pointer, ..., data at +0x10}:
// count -= 1, read pointer += 1 and wraps back to the data start at its end. v0 = count - 1, or the data start when it
// wrapped
#include "decomp_d.h"

PS2X_DECOMP(0x322430, RingBufferPop, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0);
    const uint32_t count = g.ld32(ring + 4) - 1;
    const uint32_t read = g.ld32(ring + 8) + 1;
    const uint32_t end = ring + g.ld32(ring) + 0x10;
    g.st32(ring + 4, count);
    g.st32(ring + 8, read);
    if (read != end)
    {
        ret(ctx, count);
        return;
    }
    g.st32(ring + 8, ring + 0x10);
    ret(ctx, ring + 0x10);
}
