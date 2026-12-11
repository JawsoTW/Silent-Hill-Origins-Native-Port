// 0x1CEEC8 DrawMarkMenu(menu, view): draws a mark menu (see ScrollMarkMenu 0x1CF078). After ForEach_1AF040 it draws
// the picked mark (index +0x28C) of the thirteen at 0x6A0728 with texture +0x270, then, when +0x284 is set, the
// menu's own quad (+0x0..+0xC) with texture +0x274, both with sprite 0x6A0720 scaled by 1 / view+0x80 and sent with
// CallHook730FF8_4; last a present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CEEC8, DrawMarkMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x1B0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x170}, {20, 0x140}, {16, 0x180}, {18, 0x160}, {19, 0x150}, {21, 0x130}, {22, 0x120}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0x1A0u), ctx->f[22]);
    g.stf(frame.at(0x198u), ctx->f[21]);
    g.stf(frame.at(0x190u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[31], 8);
    setReg(ctx, 17, menu);
    setReg(ctx, 20, view);
    setReg(ctx, 18, 0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    const uint32_t marks = 0x6A0728u, sprite = 0x6A0720u, layer = 0x730FC8u;

    // one quad at the four floats at q, with texture tex
    const auto drawQuad = [&](uint32_t tex, uint32_t q) {
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x100u);
        setReg(ctx, 4, quad);
        callAt(0x3124F4u); // memset(quad, 0, 0x100)
        setReg(ctx, 4, tex);
        callAt(0x1B4010u); // Submit_1B4010(tex)
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[12] = g.ldf(q);
        ctx->f[13] = g.ldf(q + 4u);
        ctx->f[14] = g.ldf(q + 8u);
        ctx->f[15] = g.ldf(q + 0xCu);
        ctx->f[17] = ctx->f[20];
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };

    setReg(ctx, 21, 0x6A0000u);
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[22] = 0.0f;
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    setReg(ctx, 3, 0x6A0000u);
    ctx->f[1] = g.ldf(view + 0x80u);
    setReg(ctx, 2, 0x730000u);
    setReg(ctx, 19, quad);
    ctx->f[21] = 1.0f;
    ctx->f[20] = div_s(1.0f, ctx->f[1]);
    setReg(ctx, 22, layer);
    for (uint32_t i = 0; i < 13; ++i)
    {
        setReg(ctx, 18, i);
        setReg(ctx, 16, marks + 16u * i);
        setReg(ctx, 2, g.ld32(menu + 0x28Cu));
        if (i == g.ld32(menu + 0x28Cu))
            drawQuad(g.ld32(menu + 0x270u), marks + 16u * i);
        setReg(ctx, 2, i + 1 < 13 ? 1u : 0u);
    }
    setReg(ctx, 18, 13u);
    setReg(ctx, 2, g.ld32(menu + 0x284u));
    setReg(ctx, 16, quad);
    if (g.ld32(menu + 0x284u) != 0)
    {
        setReg(ctx, 2, 0x730000u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        drawQuad(g.ld32(menu + 0x274u), menu);
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, view);
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110u)), 8);
    ctx->f[22] = g.ldf(frame.at(0x1A0u));
    ctx->f[21] = g.ldf(frame.at(0x198u));
    ctx->f[20] = g.ldf(frame.at(0x190u));
    retVoid(ctx); // v0 is whatever is left in it
}
