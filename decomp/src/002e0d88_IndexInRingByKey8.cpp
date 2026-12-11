// 0x2E0D88 IndexInRingByKey8(head, key): the position (0 = first) in the ring at head (next at +4) of the first node
// whose +8 is key, or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E0D88, IndexInRingByKey8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0), key = arg(ctx, 1);
    uint32_t i = 0;
    for (uint32_t n = g.ld32(head + 4); n != head; n = g.ld32(n + 4), ++i)
        if (g.ld32(n + 8) == key)
            return ret(ctx, i);
    ret(ctx, 0xFFFFFFFFu);
}
