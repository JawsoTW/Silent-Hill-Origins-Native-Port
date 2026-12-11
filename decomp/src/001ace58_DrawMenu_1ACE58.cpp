// 0x1ACE58 DrawMenu_1ACE58(menu, owner): draws a menu. Saves 8 render states through the hooks at 0x730FD8
// (+0x14 get, +0x10 set: 9, 0xE, 6, 8, 2, 0xC, 0xA, 0xB), sets its own (and state 1 to *0x3390D8), lays the menu out
// (LayoutMenu_1AD5A0), draws the backing quad (SetSpriteQuad_1B38A8 at +0x20..+0x2C in the colour 0x69B8B0 with alpha
// x
// +0x1C, then CallHook730FF8_4_1B3FE0), then the items (ApplyWithTag_2173B0 on +0x8 with +0x30 / each item's +0x4C,
// scale *0x3390D0 x +0x1C): the highlighted one (+0xC0, while *0x6F8614 is this menu) in a colour pulsing between
// 0x69B890 and 0x69B8A0 by (cos(+0xC x 4/3 x 2 x 3.1416) + 1) / 2, the others in 0x69B8B8. Restores the
// states.PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1ACE58, DrawMenu_1ACE58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0x240);
    const uint32_t hooks = 0x730FD8u, quad = frame.at(0x10), lit = frame.at(0x110), plain = frame.at(0x150);
    const uint32_t saved = frame.at(0x160);
    static const uint32_t kStates[] = {9, 0xE, 6, 8, 2, 0xC, 0xA, 0xB};
    auto getState = [&](uint32_t state, uint32_t to) { call(rdram, ctx, runtime, g.ld32(hooks + 0x14), {state, to}); };
    auto setState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(hooks + 0x10), {state, value});
    };
    auto copyColour = [&](uint32_t dst, uint32_t src) { g.st32(dst, g.ld32(src)); }; // (lwl / lwr: any alignment)
    for (uint32_t i = 0; i < 8; ++i)
        getState(kStates[i], saved + 4 * i);
    setState(9, 2);
    setState(0xE, 0);
    setState(6, 0);
    setState(8, 0);
    setState(0xC, 1);
    setState(0xA, 5);
    setState(0xB, 6);
    setState(1, g.ld32(0x3390D8u));
    const uint32_t current = g.ld32(0x6F8614u);
    call(rdram, ctx, runtime, 0x1AD5A0u, {menu});

    // the backing quad
    {
        const float alpha = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(0x69B8B3u))), g.ldf(menu + 0x1C));
        ctx->f[16] = g.ldf(hooks + 0x8);
        ctx->f[17] = FPU_DIV_S(1.0f, g.ldf(owner + 0x80));
        for (int k = 0; k < 4; ++k)
            ctx->f[12 + k] = g.ldf(menu + 0x20 + 4 * k);
        copyColour(lit, 0x69B8B0u);
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(frame.at(0), 1.0f);
        const int32_t a = cvtWS(alpha);
        g.stf(frame.at(8), 1.0f);
        g.st8(lit + 3, static_cast<uint8_t>(a));
        setReg(ctx, 8, 0x69B8B0u);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, lit, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    }

    // the colours: the plain one, and the highlight pulsing between two
    const float fade = g.ldf(menu + 0x1C);
    copyColour(plain, 0x69B8B8u);
    const float scale = FPU_MUL_S(g.ldf(0x3390D0u), fade);
    {
        float angle = FPU_MUL_S(g.ldf(menu + 0xC), asFloat(0x3FAAAAABu)); // 4/3
        angle = FPU_ADD_S(angle, angle);
        const float alpha = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(0x69B8BBu))), fade);
        ctx->f[12] = FPU_MUL_S(angle, asFloat(0x40491687u)); // about pi
        g.st8(plain + 3, static_cast<uint8_t>(cvtWS(alpha)));
    }
    call(rdram, ctx, runtime, 0x26C3A0u, {});
    const float t = FPU_MUL_S(FPU_ADD_S(ctx->f[0], 1.0f), 0.5f);
    const float a = FPU_ADD_S(t, 0.0f), b = FPU_SUB_S(1.0f, t);
    const uint32_t first = 0x69B890u, second = 0x69B8A0u;
    const uint32_t mixA = frame.at(0x120), mixB = frame.at(0x130), mix = frame.at(0x140);
    float sum[4];
    {
        const float a1 = FPU_MUL_S(g.ldf(first + 4), a), a2 = FPU_MUL_S(g.ldf(first + 8), a);
        const float a3 = FPU_MUL_S(g.ldf(first + 0xC), a), a0 = FPU_MUL_S(g.ldf(first), a);
        g.stf(mixA + 4, a1);
        g.stf(mixA + 8, a2);
        g.stf(mixA + 0xC, a3);
        g.stf(mixA, a0);
        const float b3 = FPU_MUL_S(g.ldf(second + 0xC), b), b1 = FPU_MUL_S(g.ldf(second + 4), b);
        const float b2 = FPU_MUL_S(g.ldf(second + 8), b), b0 = FPU_MUL_S(g.ldf(second), b);
        g.stf(mixB + 0xC, b3);
        g.stf(mixB + 4, b1);
        g.stf(mixB + 8, b2);
        g.stf(mixB, b0);
        sum[0] = FPU_ADD_S(b0, a0);
        sum[1] = FPU_ADD_S(b1, a1);
        sum[2] = FPU_ADD_S(b2, a2);
        sum[3] = FPU_ADD_S(b3, a3);
        for (int k = 0; k < 4; ++k)
            g.stf(mix + 4 * k, sum[k]);
    }
    for (int k = 0; k < 3; ++k) // r, g, b of the highlight: 255 x the mix, rounded
        g.st8(lit + k, static_cast<uint8_t>(cvtWS(FPU_ADD_S(FPU_MUL_S(sum[k], 255.0f), 0.5f))));
    g.st8(lit + 3, g.ld8(plain + 3));

    // the items
    auto apply = [&](uint32_t what, uint32_t where, uint32_t colour) {
        ctx->f[12] = scale;
        setReg(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x2173B0u, {g.ld32(menu + 8), what, where, colour});
    };
    apply(g.ld32(menu + 0x30), menu + 0x3C, plain);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(menu + 0xBC)); ++i)
    {
        const uint32_t item = menu + 0x1C * static_cast<uint32_t>(i);
        const bool highlighted = static_cast<uint32_t>(i) == g.ld32(menu + 0xC0) && current == menu;
        apply(g.ld32(item + 0x4C), item + 0x58, highlighted ? lit : plain);
    }
    for (uint32_t i = 0; i < 8; ++i)
        setState(kStates[i], g.ld32(saved + 4 * i));
    retVoid(ctx);
}
