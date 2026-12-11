// 0x202A28 CheckSmallPool(pool): a debug pass over a pool: a busy-wait of +0x1C rounds, a walk to the end of the list
// +0x18, then a check of the +0x1C chunk records (0x1C bytes each, from +0x10) that each one's word +0xC is set: a 0
// runs break 7. Returns the last word checked (0 when nothing was).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202A28, CheckSmallPool, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    // (the game's delay loop: +0x1C rounds of nops)
    uint32_t node = g.ld32(pool + 0x18u);
    if (node != 0)
        while ((node = g.ld32(node)) != 0)
            ;
    uint32_t last = 0;
    const int32_t chunks = static_cast<int32_t>(g.ld32(pool + 0x1Cu));
    uint32_t record = g.ld32(pool + 0x10u) + 0xCu;
    for (int32_t left = chunks; left > 0; --left, record += 0x1Cu)
    {
        last = g.ld32(record);
        if (last == 0)
            // PS2RECOMP-QUIRK: PS2Recomp's break goes to the runtime and the loop goes on; the EE traps here
            runtime->handleBreak(rdram, ctx);
    }
    ret(ctx, last);
}
