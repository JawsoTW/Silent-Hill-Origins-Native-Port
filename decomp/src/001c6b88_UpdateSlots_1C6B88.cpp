// 0x1C6B88 UpdateSlots_1C6B88(obj, f12 = t): for each of the six 0x10-byte slots from +0x29C that are active (+8):
// 0x1B40B8(slot, slot+4) with f12 = t, f13 = 0.8 and f14/f15 = the pair of floats at 0x69F1B8 + 0x20*i (swapped
// when the slot's +0xC is set); the result (0 or 1) becomes the active flag, and a slot that stops while +0x290 is set
// gives +0x294 = 1 and +0x298 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6B88, UpdateSlots_1C6B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
    uint32_t last = 0;
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t slot = obj + 0x29Cu + i * 0x10u, active = slot + 8u, swap = slot + 0xCu;
        const uint32_t pair = 0x69F1B8u + i * 0x20u;
        last = swap;
        if (g.ld32(active) == 0)
            continue;
        ctx->f[14] = g.ldf(g.ld32(swap) != 0 ? pair + 4u : pair);
        ctx->f[15] = g.ldf(g.ld32(swap) != 0 ? pair : pair + 4u);
        ctx->f[13] = asFloat(0x3F4CCCCDu);
        ctx->f[12] = t;
        setReg(ctx, 3, g.ld32(swap));
        setReg(ctx, 2, swap);
        const uint32_t still = call(rdram, ctx, runtime, 0x1B40B8u, {slot, slot + 4u}) != 0 ? 1u : 0u;
        g.st32(active, still);
        last = still;
        if (still != 0)
            continue;
        last = g.ld32(obj + 0x290u);
        if (last != 0)
        {
            g.st32(obj + 0x294u, 1);
            g.st32(obj + 0x298u, 0);
        }
    }
    ret(ctx, last);
}
