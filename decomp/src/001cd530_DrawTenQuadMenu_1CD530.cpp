// 0x1CD530 DrawTenQuadMenu(menu, args): like DrawQuadMenu_1CB028 with ten quads. After ForEach_1AF040 the part
// +0x26C is submitted (Submit_1B4010); of the ten quads in the 16-byte table at 0x6A01C8 the one numbered +0x274
// (never number 6) is set up in a cleared 0x100-byte local sprite (SetSpriteQuad_1B38A8 with 0x6A01C0, 1, its four
// floats, [0x730FE0], scale 1 / args+0x80) and drawn (CallHook730FF8_4). Last the range +0x260, when set, draws its
// marker (DrawMarker_1B6E38(range, args)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CD530, DrawTenQuadMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x1C0);
    const int saves[9][2] = {{19, 0x160}, {20, 0x150}, {16, 0x190}, {17, 0x180}, {18, 0x170}, {21, 0x140}, {22, 0x130}, {23, 0x120}, {31, 0x110}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x1B0u), ctx->f[22]);
    g.stf(frame.at(0x1A8u), ctx->f[21]);
    g.stf(frame.at(0x1A0u), ctx->f[20]);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 19, menu);
    setReg(ctx, 20, args);
    setReg(ctx, 18, 0u);
    setReg(ctx, 21, 0x6A0000u);
    setReg(ctx, 23, 6u);

    callAt(0x1AF040u); // ForEach_1AF040 (menu, args)
    ctx->f[20] = 0.0f;
    ctx->f[0] = 1.0f;
    ctx->f[1] = g.ldf(args + 0x80u);
    ctx->f[22] = div_s(1.0f, ctx->f[1]);
    ctx->f[21] = 1.0f;
    setReg(ctx, 4, g.ld32(menu + 0x26Cu));
    callAt(0x1B4010u); // Submit_1B4010
    const uint32_t sprite = frame.at(0x10u);
    setReg(ctx, 17, sprite);
    setReg(ctx, 22, 0x730FC8u);
    for (uint32_t i = 0; i < 10u; ++i)
    {
        const uint32_t quad = 0x6A01C8u + 0x10u * i;
        setReg(ctx, 16, quad);
        setReg(ctx, 2, g.ld32(menu + 0x274u));
        setReg(ctx, 4, sprite);
        if (g.ld32(menu + 0x274u) == i && i != 6u)
        {
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0x100u);
            callAt(0x3124F4u); // memset(sprite, 0, 0x100)
            ctx->f[16] = g.ldf(0x730FE0u);
            ctx->f[12] = g.ldf(quad);
            ctx->f[13] = g.ldf(quad + 4u);
            ctx->f[14] = g.ldf(quad + 8u);
            ctx->f[15] = g.ldf(quad + 0xCu);
            ctx->f[17] = ctx->f[22];
            ctx->f[18] = ctx->f[20];
            ctx->f[19] = ctx->f[20];
            g.stf(frame.at(0u), ctx->f[21]);
            g.stf(frame.at(8u), ctx->f[21]);
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 0x6A01C0u);
            setReg(ctx, 6, 1u);
            callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4
        }
        setReg(ctx, 18, i + 1u);
        setReg(ctx, 2, i + 1u < 10u ? 1u : 0u);
    }
    setReg(ctx, 16, 0x6A01C8u + 0x10u * 10u);
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, args);
        callAt(0x1B6E38u); // DrawMarker_1B6E38
    }
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ctx->f[22] = g.ldf(frame.at(0x1B0u));
    ctx->f[21] = g.ldf(frame.at(0x1A8u));
    ctx->f[20] = g.ldf(frame.at(0x1A0u));
    retVoid(ctx);
}
