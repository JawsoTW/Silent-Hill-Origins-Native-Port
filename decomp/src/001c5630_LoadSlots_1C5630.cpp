// 0x1C5630 LoadSlots_1C5630(obj): the five 0x44-byte slots at obj+0x28C: +4, +8 and +0xC cleared, then +8 = +0xC = 1
// when 0x190E98(*0x338B2C, slot+0x10) finds it, and +0 = 0; h = 0x1F48D0(), and when set, v = 0x1F4F58(h,
// *0x339898, 0), and when set, 0x1F4D20(v, the word k at 0x3398A0, slot).
// The prologue's register saves (callees can see this stack).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5630, LoadSlots_1C5630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        for (uint32_t k = 0; k < 8; ++k) // s0 .. s7 at 0x90 down to 0x20
        {
            g.st64(f.at(0x90u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x98u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), q[16]);
        g.st64(f.at(0x18u), q[17]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        const uint32_t slot = obj + 0x28Cu + k * 0x44u;
        g.st32(slot + 4u, 0);
        g.st32(slot + 0xCu, 0);
        g.st32(slot + 8u, 0);
        if (call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), g.ld32(slot + 0x10u)}) != 0)
        {
            g.st32(slot + 8u, 1);
            g.st32(slot + 0xCu, 1);
        }
        g.st32(slot, 0);
        const uint32_t name = g.ld32(0x339898u), part = g.ld32(0x3398A0u + k * 4u);
        const uint32_t h = call(rdram, ctx, runtime, 0x1F48D0u, {});
        setReg(ctx, 4, h);
        if (h == 0)
            continue;
        const uint32_t v = call(rdram, ctx, runtime, 0x1F4F58u, {h, name, 0});
        setReg(ctx, 4, v);
        if (v != 0)
            call(rdram, ctx, runtime, 0x1F4D20u, {v, part, slot});
    }
    retVoid(ctx);
}
