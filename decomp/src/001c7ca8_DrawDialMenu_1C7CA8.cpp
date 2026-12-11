// 0x1C7CA8 DrawDialMenu(menu, view): draws a dial menu. After ForEach_1AF040 it draws the dial face (texture +0x290,
// sprite 0x69F6D0) at the position from 0x3398F4.., moved 131 to the right unless Global33830CHas198 is set, turned
// by the angle +0x288 (degrees, negated, times pi/180 as 0x3C8EFA35) with RotateQuad_1B3490; then, with texture
// +0x298, the two hands: the first unless +0x27C is set and the second unless +0x280 is set (they differ only in
// their y, 0x339928 and 0x33992C). Every quad is scaled by 1 / view+0x80 and sent with CallHook730FF8_4. Last, a
// present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C7CA8, DrawDialMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x290);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x250}, {18, 0x240}, {16, 0x260}, {19, 0x230}, {20, 0x220}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x210u)), &ctx->r[31], 8);
    g.stf(frame.at(0x280u), ctx->f[22]);
    g.stf(frame.at(0x278u), ctx->f[21]);
    g.stf(frame.at(0x270u), ctx->f[20]);
    setReg(ctx, 17, menu);
    setReg(ctx, 18, view);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t face = sp + 0x10u, hand = sp + 0x110u;
    const uint32_t sprite = 0x69F6D0u, layer = 0x730FC8u;

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[1] = g.ldf(view + 0x80u);
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[22] = scale;
    setReg(ctx, 4, g.ld32(menu + 0x290u));
    callAt(0x1B4010u); // Submit_1B4010(face texture)
    setReg(ctx, 4, face);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x100u);
    callAt(0x3124F4u); // memset(face, 0, 0x100)
    const uint32_t has198 = callAt(0x1B22E8u); // Global33830CHas198
    setReg(ctx, 2, 0x340000u);
    if (has198 != 0)
        ctx->f[1] = 0.0f;
    else
    {
        setReg(ctx, 1, 0x43030000u);
        ctx->f[1] = 131.0f;
    }
    ctx->f[0] = g.ldf(0x3398F8u);
    ctx->f[12] = add_s(ctx->f[0], ctx->f[1]);
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 2, 0x730000u);
    ctx->f[14] = g.ldf(0x3398F4u);
    setReg(ctx, 20, layer);
    ctx->f[20] = 0.0f;
    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[21] = 1.0f;
    ctx->f[13] = g.ldf(0x3398FCu);
    setReg(ctx, 19, sprite);
    ctx->f[16] = g.ldf(layer + 0x18u);
    setReg(ctx, 4, face);
    ctx->f[15] = ctx->f[14];
    g.stf(sp, 1.0f);
    ctx->f[17] = scale;
    g.stf(sp + 8u, 1.0f);
    ctx->f[18] = 0.0f;
    ctx->f[19] = 0.0f;
    setReg(ctx, 6, 0u);
    setReg(ctx, 5, sprite);
    callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(face, sprite, 0)
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 1, 0x3C8EFA35u);
    ctx->f[0] = 0.0174532924f; // 0x3C8EFA35
    setReg(ctx, 4, face);
    ctx->f[14] = g.ldf(0x339900u);
    ctx->f[13] = 0.0f;
    setReg(ctx, 5, 1u);
    ctx->f[12] = mul_s(-g.ldf(menu + 0x288u), ctx->f[0]);
    callAt(0x1B3490u); // RotateQuad_1B3490(face, 1)
    setReg(ctx, 4, face);
    setReg(ctx, 5, 4u);
    callAt(0x1B3FE0u); // CallHook730FF8_4(face, 4)
    setReg(ctx, 4, g.ld32(menu + 0x298u));
    callAt(0x1B4010u); // Submit_1B4010(hand texture)
    setReg(ctx, 16, hand);
    setReg(ctx, 5, 0u);
    setReg(ctx, 4, hand);
    setReg(ctx, 6, 0x100u);
    callAt(0x3124F4u); // memset(hand, 0, 0x100)

    // one hand at height y (both the same apart from that)
    const auto drawHand = [&](uint32_t yAt, bool first) {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, 0x340000u);
        if (first)
            setReg(ctx, 7, 0x340000u); // only the first hand leaves the page base in a3
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[14] = g.ldf(0x33991Cu);
        ctx->f[15] = g.ldf(0x339920u);
        ctx->f[12] = g.ldf(0x339924u);
        ctx->f[13] = g.ldf(yAt);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 4, hand);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(hand, sprite, 1)
        setReg(ctx, 4, hand);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(hand, 4)
    };
    const uint32_t first = g.ld32(menu + 0x27Cu);
    setReg(ctx, 3, first);
    if (first == 0)
        drawHand(0x339928u, true);
    setReg(ctx, 2, g.ld32(menu + 0x280u));
    if (g.ld32(menu + 0x280u) == 0)
        drawHand(0x33992Cu, false);

    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, view);
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x210u)), 8);
    ctx->f[22] = g.ldf(frame.at(0x280u));
    ctx->f[21] = g.ldf(frame.at(0x278u));
    ctx->f[20] = g.ldf(frame.at(0x270u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
