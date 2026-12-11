// 0x1CAAE8 ScrollDialMenu(menu, step, amount f12): input step of a menu with four dial points (a table of 0x1C-byte
// entries at 0x69FC34: x, y, and the reach just before them). After UseSlot_1AE9B0:
// - step 0x15: the first point within reach of the range +0x260 (V2dLength24EAD0) while nothing is grabbed (+0x27C)
//   is grabbed: a sound plays (PlayHandleSound_174958 on +0x264), +0x27C = 1 and +0x280 = its index;
// - step 0x1F with something grabbed: a sound plays (PlayHandleSound_1749E0) and it is let go (+0x27C = 0). For
//   points 1 and 2 it notifies the holder at 0x6B46C8 (NotifyAndRelease) unless that is the one at 0x701A70 or is
//   empty, sets +0x270 when point 1 was let go with +0x268 set or point 2 with +0x268 clear, clears +0x26C and ends
//   the action of +0x44 (EndAction_1AFB78(owner, 1, 1)); other points play PlayHandleSound_174A68. Either way
//   +0x280 becomes 5;
// - step 3 sets +0x26C.
// Then a present range is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CAAE8, ScrollDialMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x90}, {20, 0x50}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {21, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 20, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t points = 0x69FC34u;

    callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
    if (step == 0x15u)
    {
        setReg(ctx, 21, 1u);
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint32_t pt = points + 0x1Cu * i;
            setReg(ctx, 19, i);
            setReg(ctx, 17, pt);
            setReg(ctx, 18, pt - 4u);
            setReg(ctx, 4, sp);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 8u);
            callAt(0x3124F4u); // memset(delta, 0, 8)
            const uint32_t range = g.ld32(menu + 0x260u);
            setReg(ctx, 3, range);
            ctx->f[2] = g.ldf(pt + 4u);
            ctx->f[1] = sub_s(g.ldf(range), g.ldf(pt));
            g.stf(sp, ctx->f[1]);
            ctx->f[0] = sub_s(g.ldf(range + 4u), ctx->f[2]);
            g.stf(sp + 4u, ctx->f[0]);
            setReg(ctx, 4, sp);
            callAt(0x24EAD0u); // V2dLength24EAD0
            ctx->f[1] = g.ldf(pt - 4u);
            if (lt_s(ctx->f[0], ctx->f[1]))
            {
                setReg(ctx, 2, g.ld32(menu + 0x27Cu));
                if (g.ld32(menu + 0x27Cu) == 0)
                {
                    setReg(ctx, 4, g.ld32(menu + 0x264u));
                    callAt(0x174958u); // PlayHandleSound_174958
                    g.st32(menu + 0x27Cu, 1u);
                    g.st32(menu + 0x280u, i);
                }
            }
            setReg(ctx, 2, i + 1 < 4 ? 1u : 0u);
        }
        setReg(ctx, 19, 4u);
        setReg(ctx, 17, points + 0x70u);
        setReg(ctx, 18, points + 0x6Cu);
    }
    else if (step == 0x1Fu)
    {
        setReg(ctx, 2, g.ld32(menu + 0x27Cu));
        if (g.ld32(menu + 0x27Cu) != 0)
        {
            setReg(ctx, 4, g.ld32(menu + 0x264u));
            callAt(0x1749E0u); // PlayHandleSound_1749E0
            const uint32_t which = g.ld32(menu + 0x280u);
            g.st32(menu + 0x27Cu, 0u);
            if (which - 1u < 2u)
            {
                setReg(ctx, 3, 0x700000u);
                const uint32_t holder = g.ld32(0x6B46C8u);
                setReg(ctx, 4, holder);
                setReg(ctx, 5, sp + 0x20u);
                setReg(ctx, 2, g.ld32(0x701A70u));
                g.st32(sp + 0x20u, 0u);
                if (holder != g.ld32(0x701A70u))
                {
                    setReg(ctx, 2, g.ld32(holder));
                    if (g.ld32(holder) != 0)
                    {
                        g.st32(sp + 0x10u, holder);
                        setReg(ctx, 4, sp + 0x10u);
                        g.st32(sp + 0x14u, sp + 0x20u);
                        callAt(0x1FF460u); // NotifyAndRelease(&{holder, &zero})
                    }
                }
                const uint32_t flag268 = g.ld32(menu + 0x268u);
                const uint32_t now = g.ld32(menu + 0x280u);
                setReg(ctx, 3, now);
                if (flag268 != 0 ? now == 1u : now == 2u)
                    g.st32(menu + 0x270u, 1u);
                g.st32(menu + 0x26Cu, 0u);
                setReg(ctx, 5, 1u);
                setReg(ctx, 4, g.ld32(menu + 0x44u));
                setReg(ctx, 6, 1u);
                callAt(0x1AFB78u); // EndAction_1AFB78(owner, 1, 1)
            }
            else
            {
                setReg(ctx, 4, g.ld32(menu + 0x264u));
                callAt(0x174A68u); // PlayHandleSound_174A68
            }
            setReg(ctx, 2, 5u);
            g.st32(menu + 0x280u, 5u);
        }
    }
    else if (step == 3u)
    {
        setReg(ctx, 2, 1u);
        g.st32(menu + 0x26Cu, 1u);
    }
    else
        setReg(ctx, 2, 3u);

    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xA0u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
