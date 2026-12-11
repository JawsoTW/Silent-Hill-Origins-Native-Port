// 0x1E5218 DrawLightRays(screen): draws n = round(0x33E758) rays (sprites, through 0x1E7438(register, value))
// around the screen centre. 0x33E758 is raised to at least 1. Alpha = 2π * 0x33E75C * 0x33E760 / n * 128, clamped
// to 0..0xFF, colour (a, a, a, 0x80); alpha 0x42 = 0x8000000068, prim 0x156 and a scissor 0x08 from the screen
// size (+0 / +4, divided by 8 rounded toward zero). Ray k is at angle 2π * 0x33E764 + 0.1 + k * 2π / n with radius
// 0x33E760 (y) and 0x33E760 / (aspect / 1.333) (x; aspect = width / height, also / 1.333 when the word at
// (0x33830C)+0x198 is set): corners from sin / cos (0x26C590 / 0x26C3A0) * 16 around (0x180, 0xA0) and the screen
// size / 4 at 0x1400. Ends with scissor 8 = 0. v0 is the last call's.
// 0xD0-byte frame: return address at +0, fp +0x10, s7 +0x20, s6 +0x30, s5..s0 +0x40..+0x90, f20..f24 +0xA0..+0xC0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E5218, DrawLightRays, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCount = 0x33E758u, kA = 0x33E75Cu, kRadius = 0x33E760u, kAngle = 0x33E764u;
    const uint32_t screen = arg(ctx, 0);
    Frame f(ctx, 0xD0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.st64(f.at(0), reg64(ctx, 31));
    for (int i = 0; i < 5; ++i)
        g.stf(f.at(0xA0u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 19, screen);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto trunc = [](uint32_t v, int sh) // v / 2^sh rounded toward zero
    {
        const int32_t i = static_cast<int32_t>(v);
        return static_cast<uint32_t>((i > -1 ? i : i + ((1 << sh) - 1)) >> sh);
    };
    const float one = fbits(0x3F800000u), pi = fbits(0x40490FD0u);

    float strength = mul_s(g.ldf(kA), g.ldf(kRadius));
    strength = mul_s(add_s(strength, strength), pi);
    if (lt_s(g.ldf(kCount), one))
        g.stf(kCount, one);
    const int32_t raw = cvtws(mul_s(div_s(strength, g.ldf(kCount)), fbits(0x43000000u)));
    const uint32_t alpha = raw < 0 ? 0u : raw < 0x100 ? static_cast<uint32_t>(raw) : 0xFFu;
    const uint32_t sx = trunc(g.ld32(screen), 3), sy = trunc(g.ld32(screen + 4u), 3);
    gs(0x42u, 0x8000000068ull);
    const uint32_t cx = sx + 0x180u, cy = sy + 0xA0u;
    setReg64(ctx, 6, 0x80000000ull);
    gs(1u, alpha | (static_cast<uint64_t>(alpha) << 8) | (static_cast<uint64_t>(alpha) << 16) | 0x80000000ull);
    gs(0u, 0x156u);
    const uint64_t scissor = (x64(sx + 0x17Fu) << 14) | 0xAu | 0x1800u | 0xA0000000ull;
    gs(8u, scissor | (x64(sy + 0x9Fu) << 34));

    const float aspect = div_s(cvtsw(static_cast<int32_t>(g.ld32(screen))), cvtsw(static_cast<int32_t>(g.ld32(screen + 4u))));
    float angle = mul_s(g.ldf(kAngle), pi);
    const float radius = g.ldf(kRadius);
    const float count = g.ldf(kCount);
    float ry = radius;
    angle = add_s(angle, angle);
    const uint32_t wide = g.ld32(g.ld32(0x33830Cu) + 0x198u);
    const float aspect2 = div_s(aspect, fbits(0x3FAAAAABu));
    const float step = div_s(fbits(0x40C90FD0u), count);
    const float rx = div_s(radius, aspect2);
    angle = add_s(angle, fbits(0x3DCCCCCDu));
    if (wide != 0)
        ry = div_s(ry, fbits(0x3FAAAAA8u));
    int32_t n = cvtws(add_s(count, fbits(0x3F000000u)));
    if (n > 0)
    {
        const float sixteen = fbits(0x41800000u);
        do
        {
            --n;
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C590u);
            uint32_t s1 = static_cast<uint32_t>(cvtws(mul_s(mul_s(ctx->f[0], ry), sixteen)));
            ctx->f[12] = angle;
            angle = add_s(angle, step);
            call(rdram, ctx, runtime, 0x26C3A0u);
            uint32_t s0 = static_cast<uint32_t>(cvtws(mul_s(mul_s(ctx->f[0], rx), sixteen)));
            s1 += 4u;
            s0 += 4u;
            gs(3u, x64(s1 + 8u + 0x1800u) | (x64(s0 + 0xA00u + 8u) << 16));
            gs(5u, 0x1400u);
            s0 = s0 - 8u + (cy << 4);
            s1 = s1 - 8u + (cx << 4);
            gs(3u, x64(s1) | (x64(s0) << 16));
            const uint32_t h = g.ld32(screen + 4u), w = g.ld32(screen);
            setReg64(ctx, 6, x64(w));
            gs(5u, x64((trunc(w, 2) << 4) + 0x1400u) | (x64(trunc(h, 2) << 4) << 16));
            ctx->f[12] = angle; // the loop branch's delay slot
        } while (n != 0);
    }
    gs(8u, 0u);
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    for (int i = 0; i < 5; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xA0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
