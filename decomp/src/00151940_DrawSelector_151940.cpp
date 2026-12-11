// 0x151940 DrawSelector_151940(menu, view): with GetCurrent702D34 (0x216EA0)(0) set (else returns 0), tags it with
// ApplyWithTag (0x2173B0)(cur, *CurEntry14_33EA30 (0x1F35A0)(), 0x338548, 0x6924E8, 1) (f12 = the float 0x33853C),
// then draws five slots in a row starting at the position in 0x692508: each picks the colour word 0x6924F0 (or
// 0x6924F8 for slot menu+0xC), runs the hook in 0x730FE8 (1, **(0x338560 + 12 * slot)), and draws a quad with
// func_1B38A8 (0x1B38A8)(sp+0x30, colour, 0) (f12-f19 = x, y, the size in 0x692500 / 0x692504, the word 0x730FE0,
// 1 / view+0x80, 0, 0; 1.0 at sp+0 / sp+8), flushed with CallHook730FF8_4 (0x1B3FE0)(sp+0x30, 4); x steps by
// 0x692500 + 0x692510 and y by 0x692514. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x151940, DrawSelector_151940, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t view = arg(ctx, 1);
    const Frame frame(ctx, 0x200);
    const uint32_t cur = call(rdram, ctx, runtime, 0x216EA0u, {0});
    if (cur == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x1F35A0u, {});
    ctx->f[12] = g.ldf(0x33853Cu);
    call(rdram, ctx, runtime, 0x2173B0u, {cur, g.ld32(entry), 0x338548u, 0x6924E8u, 1});

    // PS2RECOMP-QUIRK: div.s / add.s go through the recompiler's FPU helpers.
    const float invScale = div_s(1.0f, g.ldf(view + 0x80));
    const float gapX = g.ldf(0x692510u);
    const float width = g.ldf(0x692500u);
    const uint32_t pos = frame.at(0x10), colour = frame.at(0x20), quad = frame.at(0x30);
    g.stu64(pos, g.ldu64(0x692508u));
    setReg(ctx, 7, 0x692508u); // a3 as the first hook call sees it
    uint32_t names = 0x338560u;
    for (int32_t slot = 0; slot < 5; slot++, names += 0xC)
    {
        const int32_t selected = int32_t(g.ld32(menu + 0xC));
        g.st32(colour, g.ld32(0x6924F0u));
        setReg(ctx, 6, 0x6924F0u);
        if (slot == selected)
        {
            const uint32_t word = g.ld32(0x6924F8u);
            setReg(ctx, 4, 0x6924F8u);
            setReg(ctx, 7, word);
            g.st32(colour, word);
        }
        const uint32_t hook = g.ld32(0x730FE8u);
        call(rdram, ctx, runtime, hook, {1, g.ld32(g.ld32(names))});

        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = invScale;
        ctx->f[15] = g.ldf(0x692504u);
        ctx->f[18] = 0.0f;
        ctx->f[13] = g.ldf(pos + 4);
        ctx->f[19] = 0.0f;
        ctx->f[14] = g.ldf(0x692500u);
        ctx->f[12] = g.ldf(pos);
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});

        setReg(ctx, 7, 0x692510u);
        const float stepX = add_s(width, gapX);
        const float stepY = g.ldf(0x692514u);
        const float x = add_s(g.ldf(pos), stepX);
        const float y = add_s(g.ldf(pos + 4), stepY);
        ctx->f[3] = stepX;
        ctx->f[2] = stepY;
        ctx->f[0] = x;
        ctx->f[1] = y;
        g.stf(pos, x);
        g.stf(pos + 4, y);
    }
    ret(ctx, 0);
}
