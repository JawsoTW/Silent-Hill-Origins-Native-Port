// 0x1E55B8 DrawGlowEffect(screen, scene): sets the glow parameters (0x33E758 ray count 6, 0x33E75C 1, 0x33E760 1.5,
// colour scale 0x33E748..0x33E754 = 1, alphas 0x33E740 = 0.6 / 0x33E744 = 0.3, angle 0x33E764 = 0), calls
// 0x161660(scene+4 -> +0x10), then four GS packets (0x1E73E8(1) .. 0x1E7280(0), registers by 0x1E7438):
// 1) copy the screen into the work buffer (scissor from screen +0 / +4, frame 0x4C at width * height / 1024 |
//    0x80000, tex0 6 from the saved base 0x6B34C8 and width / 64, colour 0x80808080), then 0x22E3E0(screen+0xC, 0x101);
// 2) tex0 = the work buffer (width * height / 32 | 0x24020000 | 0x600000000), colour from the two alphas
//    (0x33E740 * 255 three times, 0x33E744 * 128), then 0x22E3E0(screen+0x10, 0x101);
// 3) DrawLightRays 0x1E5218(screen), 0x4C back, the work buffer texture, prim 0x11E, colour (r, g, b, 0x80) from
//    0x33E748..0x33E750 * 0x33E754 * 128, alpha 0x8000000068, then 0x22E3E0(screen+0x14, 0x101), whose v0 is returned.
// Colour parts are clamped to 0..0xFF; divisions round toward zero. 0xA0-byte frame: return address at +0, fp +0x10,
// s7..s0 at +0x20..+0x90.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E55B8, DrawGlowEffect, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), scene = arg(ctx, 1);
    Frame f(ctx, 0xA0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    const float one = fbits(0x3F800000u);
    g.stf(0x33E758u, fbits(0x40C00000u));
    g.stf(0x33E75Cu, one);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.stf(0x33E760u, fbits(0x3FC00000u));
    g.stf(0x33E748u, one);
    g.stf(0x33E74Cu, one);
    g.stf(0x33E750u, one);
    g.stf(0x33E754u, one);
    g.st64(f.at(0), reg64(ctx, 31));
    g.stf(0x33E740u, fbits(0x3F19999Au));
    g.stf(0x33E744u, fbits(0x3E99999Au));
    g.st32(0x33E764u, 0u);
    setReg64(ctx, 21, screen);
    setReg(ctx, 23, 0x6B0000u);
    setReg(ctx, 30, 0x340000u);
    setReg(ctx, 20, 0x340000u);
    setReg(ctx, 19, 0x340000u);
    setReg64(ctx, 18, ~0ull);
    for (int r = 6; r <= 11; ++r)
        setReg(ctx, r, 0x340000u);
    call(rdram, ctx, runtime, 0x161660u, {g.ld32(scene + 4u) + 0x10u});

    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto clampByte = [](int32_t v) { return v < 0 ? 0u : v < 0x100 ? static_cast<uint32_t>(v) : 0xFFu; };

    const int32_t area = static_cast<int32_t>(g.ld32(screen) * g.ld32(screen + 4u));
    const int32_t areaR = area > -1 ? area : area + 0x1F;
    const uint64_t base = (g.ld64(0x6B34C8u) & 0x1FFu) << 5;
    const uint64_t workTex = x64(static_cast<uint32_t>(areaR >> 5) | 0x24020000u) | 0x600000000ull;
    setReg64(ctx, 22, workTex);
    setReg64(ctx, 5, x64(static_cast<uint32_t>(area)));
    setReg64(ctx, 6, 0x600000000ull);
    setReg(ctx, 7, 0x24020000u);
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x18u, 0u);
    gs(0x40u, (x64(g.ld32(screen)) << 16) | (x64(g.ld32(screen + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x42u, 0x58u);
    gs(0x47u, 0x30002u);
    gs(0x4Cu, x64(static_cast<uint32_t>(areaR >> 10) | 0x80000u));
    const int32_t w = static_cast<int32_t>(g.ld32(screen));
    gs(6u, base | (x64(static_cast<uint32_t>((w > -1 ? w : w + 0x3F) >> 6)) << 14) | 0x668000000ull);
    gs(0x14u, 0x261u);
    gs(1u, 0x80808080u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(screen + 0xCu), 0x101u});

    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(6u, workTex);
    const uint64_t a = clampByte(cvtws(mul_s(g.ldf(0x33E740u), fbits(0x437F0000u))));
    const int32_t rawB = cvtws(mul_s(g.ldf(0x33E744u), fbits(0x43000000u)));
    setReg64(ctx, 19, x64(static_cast<uint32_t>(rawB)));
    const uint64_t b = clampByte(rawB);
    gs(1u, a | (a << 8) | (a << 16) | (b << 24));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(screen + 0x10u), 0x101u});

    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    call(rdram, ctx, runtime, 0x1E5218u, {screen});
    gs(0x4Cu, g.ld64(0x6B34C8u));
    gs(6u, workTex);
    gs(0x47u, 0x30002u);
    gs(0u, 0x11Eu);
    const float scale = g.ldf(0x33E754u);
    const float cr = g.ldf(0x33E748u), cg = g.ldf(0x33E74Cu), cb = g.ldf(0x33E750u);
    const float k128 = fbits(0x43000000u);
    const int32_t rr = cvtws(mul_s(mul_s(cr, scale), k128));
    const int32_t rg = cvtws(mul_s(mul_s(cg, scale), k128));
    const int32_t rb = cvtws(mul_s(mul_s(cb, scale), k128));
    const uint64_t r8 = clampByte(rr), g8 = clampByte(rg), b8 = clampByte(rb);
    setReg64(ctx, 8, x64(static_cast<uint32_t>(rb)));
    setReg64(ctx, 11, r8);
    gs(1u, r8 | (g8 << 8) | (b8 << 16) | 0x80000000ull);
    gs(0x42u, 0x8000000068ull);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(screen + 0x14u), 0x101u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
