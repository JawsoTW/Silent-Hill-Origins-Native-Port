// 0x1B8908 Draw_1B8908(obj) (a virtual method; nothing calls it by jal): after the base 0x1AF040, the rect obj+0..+0xC
// is copied to the stack (through a zeroed second copy) and scaled to the screen by 0x1B3680. While the flag +0x268
// is set and the count +0x328 is under 11 with fewer than 11 since the mark +0x32C, the rect's y is pushed down by
// (11 - that) * value(+0x258 method +0x10C) * 0x216F08() * 0.5. Then the picture +0x26C (texture +0x330) is drawn
// through 0x2173B0 with f12 = that method's value again, the table 0x69CFB8 and the flag (+0x268 != 0); the result
// goes to +0x314. Four child parts then get shown (method +0xFC with 1) or hidden (0, and their two counters zeroed
// and one float reset): +0x290 by that result, +0x28C by +0x318, +0x294 shown unless +0x264 is 1, +0x298 shown unless
// +0x264 equals +0x260.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B8908, Draw_1B8908, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50); // the rect at +0, its zeroed copy at +0x10, f21 / f20 saved at +0x48 / +0x40
    const uint32_t obj = arg(ctx, 0);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    call(rdram, ctx, runtime, 0x1AF040u, {obj});

    const uint32_t rect = frame.at(0), copy = frame.at(0x10u);
    call(rdram, ctx, runtime, 0x3124F4u, {copy, 0u, 0x10u}); // memset
    for (uint32_t i = 0; i < 0x10u; i += 4)
        g.st32(copy + i, g.ld32(obj + i));
    g.st64(rect, g.ld64(copy));
    g.st64(rect + 8u, g.ld64(copy + 8u));
    call(rdram, ctx, runtime, 0x1B3680u, {rect, rect + 4u, rect + 8u, rect + 0xCu});

    // the object's own virtual method +0x10C (this adjusted by the short at +0x108), given a1 = the table
    auto ownValue = [&](bool setA1) {
        const uint32_t vt = g.ld32(obj + 0x258u);
        const uint32_t self = obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x108u)));
        if (setA1)
            call(rdram, ctx, runtime, g.ld32(vt + 0x10Cu), {self, vt});
        else
            call(rdram, ctx, runtime, g.ld32(vt + 0x10Cu), {self});
        return ctx->f[0];
    };
    if (g.ld32(obj + 0x268u) != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x328u));
        if (count < 11)
        {
            const int32_t since = count - static_cast<int32_t>(g.ld32(obj + 0x32Cu));
            if (since < 11)
            {
                ctx->f[20] = cvtsw(11 - since);
                ctx->f[21] = ownValue(true);
                call(rdram, ctx, runtime, 0x216F08u);
                ctx->f[20] = mul_s(mul_s(mul_s(ctx->f[20], ctx->f[21]), ctx->f[0]), 0.5f);
                g.stf(rect + 4u, add_s(g.ldf(rect + 4u), ctx->f[20]));
            }
        }
    }
    ctx->f[12] = ownValue(false);
    const uint32_t shown = call(rdram, ctx, runtime, 0x2173B0u,
                                {g.ld32(obj + 0x330u), g.ld32(obj + 0x26Cu), rect, 0x69CFB8u, g.ld32(obj + 0x268u) != 0 ? 1u : 0u});
    g.st32(obj + 0x314u, shown);

    // a child part's virtual method +0xFC (this adjusted by the short at +0xF8), (show, a2 = the part)
    auto setShown = [&](uint32_t slot, uint32_t on) {
        const uint32_t part = g.ld32(obj + slot), vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), on, part});
    };
    // hide: and zero the part's two counters, then reset one of its floats from obj
    auto hide = [&](uint32_t slot, uint32_t counters, uint32_t from, uint32_t to) {
        setShown(slot, 0);
        const uint32_t part = g.ld32(obj + slot);
        ctx->f[0] = g.ldf(obj + from);
        g.st32(obj + counters, 0);
        g.st32(obj + counters + 4u, 0);
        g.stf(part + to, ctx->f[0]);
        setReg(ctx, 2, part);
    };
    if (shown != 0)
        setShown(0x290u, 1);
    else
        hide(0x290u, 0x2D8u, 0x2E4u, 4u);
    if (g.ld32(obj + 0x318u) != 0)
        setShown(0x28Cu, 1);
    else
        hide(0x28Cu, 0x2C4u, 0x2D0u, 4u);
    if (g.ld32(obj + 0x264u) == 1)
        hide(0x294u, 0x2ECu, 0x2F8u, 0u);
    else
        setShown(0x294u, 1);
    if (g.ld32(obj + 0x264u) == g.ld32(obj + 0x260u))
        hide(0x298u, 0x300u, 0x30Cu, 0u);
    else
        setShown(0x298u, 1);
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    retVoid(ctx);
}
