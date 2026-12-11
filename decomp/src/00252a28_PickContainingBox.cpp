// 0x252A28 PickContainingBox(object, counter): a for-each callback over world sectors: when none is picked yet (the
// state 0x735618: current +0x20 = -1) or the point at +0x24..+0x2C lies inside object's box (the block object + the
// offset at 0x735620: max +0x1C..+0x24, min +0x28..+0x30; per axis p <= max, then min <= p), the block goes into +0x30 and
// *counter into +0x20. The block's +0x10 is cleared and *counter grows. Returns object (all of a0); f0 is left as
// the tests leave it.
// Reached only through a pointer; its funcs2 entry 0x252A10 starts with six dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252A28, PickContainingBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object), counter = reg(ctx, 5);
    constexpr uint32_t kState = 0x735618u;
    const uint32_t block = o + g.ld32(kState + 8u);
    bool pick = true;
    if (g.ld32(kState + 0x20u) != 0xFFFFFFFFu)
        for (uint32_t c = 0; c < 3 && pick; ++c)
        {
            const float p = g.ldf(kState + 0x24u + c * 4u);
            const float hi = g.ldf(block + 0x1Cu + c * 4u);
            ctx->f[0] = hi;
            pick = p <= hi;
            if (pick)
            {
                const float lo = g.ldf(block + 0x28u + c * 4u);
                ctx->f[0] = lo;
                pick = lo <= p;
            }
        }
    if (pick)
    {
        g.st32(kState + 0x30u, block);
        g.st32(kState + 0x20u, g.ld32(counter));
    }
    g.st32(o + g.ld32(kState + 8u) + 0x10u, 0);
    g.st32(counter, g.ld32(counter) + 1u);
    setReg64(ctx, 2, object);
    retVoid(ctx);
}
