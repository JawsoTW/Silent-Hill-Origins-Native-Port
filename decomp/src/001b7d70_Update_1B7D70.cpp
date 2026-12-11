// 0x1B7D70 Update_1B7D70(obj, view) (a virtual method of the menu page of 0x1B76F8): after the base 0x1AEFE0, the
// page's opening runs by the stage +0x2F0 with the frame time dt (the timer 0x1D8030()+8):
//  0: with a source +0x2B0 and nothing made yet (+0x2DC, +0x2B4), the picture named "<source+0x60 name>N4.jpg" ("W"
//     instead of "4" when *(*0x33830C + 0x198) is set) is loaded into +0x2DC (0x1B4390); without one a 64-byte item
//     is made (0x2023C0(0x40, 2), 0x1B4BD0) into +0x2B4 and started (0x1B4548(item, 1), f12 = 38 when locked +0x260,
//     else 45). Then stage 1.
//  1: the fade +0x2E0 and the alpha +0x2E4 rise by dt * *0x3392A4 (to 1); the fade reaching 1 starts stage 2
//     (+0x2EC = 0).
//  2: the wait +0x2EC rises by dt * *0x3392AC; at 1, stage 3.
//  3: the title alpha +0x2E8 rises by dt * *0x3392A8 (to 1) while the fade falls by as much (to 0.2); the alpha
//     rises as in stage 1.
//  4: all at the end (alpha 1, fade 0.2, title alpha 1).
// Then when locked, the item +0x2B4 (if any) is updated by 0x1B4DA8 (f12 = view+4); else the two arrows slide
// (0x1B4078 at 0.33 from +0x2C8 toward +0x2D4 - 10 / +0x2D8 + 10, positions +0x2CC / +0x2D0 copied to the parts
// +0x2A8 / +0x2A4) while their flags +0x2B8 / +0x2BC are set, the flags keeping whether they are still moving.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B7D70, Update_1B7D70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x130); // the picture name at +0
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    constexpr uint32_t kFadeSpeed = 0x3392A4u, kTitleSpeed = 0x3392A8u, kWaitSpeed = 0x3392ACu;
    call(rdram, ctx, runtime, 0x1AEFE0u, {obj, view});
    const uint32_t timer = call(rdram, ctx, runtime, 0x1D8030u);
    setReg(ctx, 5, timer); // a1 (what the game leaves there)
    auto dtTimes = [&](uint32_t speed) { return mul_s(g.ldf(timer + 8u), g.ldf(speed)); };

    switch (g.ld32(obj + 0x2F0u))
    {
    case 0:
    {
        const uint32_t source = g.ld32(obj + 0x2B0u);
        setReg(ctx, 6, source); // a2: the game keeps the source, then its name, there (callees see it)
        if (source != 0 && g.ld32(obj + 0x2DCu) == 0 && g.ld32(obj + 0x2B4u) == 0)
        {
            const uint32_t name = g.ld32(source + 0x60u);
            setReg(ctx, 6, name);
            if (name != 0)
            {
                const uint32_t wide = g.ld32(g.ld32(0x33830Cu) + 0x198u);
                call(rdram, ctx, runtime, 0x313F10u, // sprintf(buf, "%s%c%c.jpg", name, 'N', wide ? 'W' : '4')
                     {frame.at(0), 0x69CC18u, name, 0x4Eu, wide == 0 ? 0x34u : 0x57u, 0x34u});
                g.st32(obj + 0x2DCu, call(rdram, ctx, runtime, 0x1B4390u, {frame.at(0), 0u}));
            }
            if (g.ld32(obj + 0x2DCu) == 0)
            {
                const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
                const uint32_t item = call(rdram, ctx, runtime, 0x1B4BD0u, {mem});
                g.st32(obj + 0x2B4u, item);
                const uint32_t locked = g.ld32(obj + 0x260u);
                setReg(ctx, 6, locked); // a2 (the game loads the lock there)
                ctx->f[12] = locked != 0 ? 38.0f : 45.0f;
                call(rdram, ctx, runtime, 0x1B4548u, {item, 1u});
            }
        }
        g.st32(obj + 0x2F0u, 1);
        break;
    }
    case 1:
    {
        const float fade = add_s(g.ldf(obj + 0x2E0u), dtTimes(kFadeSpeed));
        g.stf(obj + 0x2E0u, fade);
        g.stf(obj + 0x2E4u, add_s(g.ldf(obj + 0x2E4u), dtTimes(kFadeSpeed)));
        if (le_s(1.0f, fade))
        {
            g.stf(obj + 0x2E0u, 1.0f);
            g.st32(obj + 0x2F0u, 2);
            g.st32(obj + 0x2ECu, 0);
        }
        ctx->f[0] = g.ldf(obj + 0x2E4u);
        if (le_s(1.0f, ctx->f[0]))
            g.stf(obj + 0x2E4u, 1.0f);
        break;
    }
    case 2:
    {
        ctx->f[0] = add_s(g.ldf(obj + 0x2ECu), dtTimes(kWaitSpeed));
        g.stf(obj + 0x2ECu, ctx->f[0]);
        if (le_s(1.0f, ctx->f[0]))
            g.st32(obj + 0x2F0u, 3);
        break;
    }
    case 3:
    {
        const float title = add_s(g.ldf(obj + 0x2E8u), dtTimes(kTitleSpeed));
        g.stf(obj + 0x2E8u, title);
        g.stf(obj + 0x2E0u, sub_s(g.ldf(obj + 0x2E0u), dtTimes(kTitleSpeed)));
        if (le_s(1.0f, title))
            g.stf(obj + 0x2E8u, 1.0f);
        if (lt_s(g.ldf(obj + 0x2E0u), 0.2f))
            g.stf(obj + 0x2E0u, 0.2f);
        ctx->f[0] = add_s(g.ldf(obj + 0x2E4u), dtTimes(kFadeSpeed));
        g.stf(obj + 0x2E4u, ctx->f[0]);
        if (le_s(1.0f, ctx->f[0]))
            g.stf(obj + 0x2E4u, 1.0f);
        break;
    }
    case 4:
        g.stf(obj + 0x2E4u, 1.0f);
        g.stf(obj + 0x2E0u, 0.2f);
        g.stf(obj + 0x2E8u, 1.0f);
        ctx->f[0] = 0.2f;
        break;
    default:
        break;
    }

    if (const uint32_t locked = g.ld32(obj + 0x260u))
    {
        setReg(ctx, 2, locked);
        if (const uint32_t item = g.ld32(obj + 0x2B4u))
        {
            ctx->f[12] = g.ldf(view + 4u);
            call(rdram, ctx, runtime, 0x1B4DA8u, {item});
        }
        return retVoid(ctx);
    }
    // an arrow slides from +0x2C8 toward its target; the flag keeps whether it is still moving
    auto slide = [&](uint32_t flag, uint32_t state, uint32_t position, uint32_t target, float by, uint32_t part) {
        const float to = g.ldf(obj + target);
        ctx->f[12] = g.ldf(view + 4u);
        ctx->f[13] = 0.33f;
        ctx->f[14] = g.ldf(obj + 0x2C8u);
        ctx->f[15] = by < 0 ? sub_s(to, 10.0f) : add_s(to, 10.0f);
        ctx->f[16] = to;
        const uint32_t moving = call(rdram, ctx, runtime, 0x1B4078u, {obj + state, obj + position});
        setReg(ctx, 2, moving != 0 ? 1u : 0u);
        ctx->f[0] = g.ldf(obj + position);
        const uint32_t p = g.ld32(obj + part);
        g.st32(obj + flag, moving != 0 ? 1u : 0u);
        g.stf(p + 4u, ctx->f[0]);
    };
    if (g.ld32(obj + 0x2B8u) != 0)
        slide(0x2B8u, 0x2C0u, 0x2CCu, 0x2D4u, -10.0f, 0x2A8u);
    const uint32_t second = g.ld32(obj + 0x2BCu);
    setReg(ctx, 2, second);
    if (second != 0)
        slide(0x2BCu, 0x2C4u, 0x2D0u, 0x2D8u, 10.0f, 0x2A4u);
    retVoid(ctx);
}
