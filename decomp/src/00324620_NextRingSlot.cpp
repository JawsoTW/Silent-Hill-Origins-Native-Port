// 0x324620 NextRingSlot(ring): ring = {..., slots +0x14, count +0x18, ..., position +0x24}: k = position % count
// (signed), position = k + 1, returns slots + k * 64. A count of 0 runs the break the compiler put there (as the
// original; the remainder is then the position itself, as the EE gives).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x324620, NextRingSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0);
    const int32_t position = static_cast<int32_t>(g.ld32(ring + 0x24)), count = static_cast<int32_t>(g.ld32(ring + 0x18));
    int32_t k;
    if (count == 0)
        k = position;
    else if (count == -1 && position == INT32_MIN)
        k = 0;
    else
        k = position % count;
    if (count == 0)
        runtime->handleBreak(rdram, ctx);
    const uint32_t slots = g.ld32(ring + 0x14);
    g.st32(ring + 0x24, static_cast<uint32_t>(k) + 1);
    ret(ctx, slots + (static_cast<uint32_t>(k) << 6));
}
