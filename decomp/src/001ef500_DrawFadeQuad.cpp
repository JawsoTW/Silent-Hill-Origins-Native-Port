// 0x1EF500 DrawFadeQuad(rect, alpha in f12): draws a black quad over the screen through the render function table at
// 0x730FD8 (+0x10 set state, +0x20 draw). alpha is clamped to 0..1 and scaled to a byte (at least 1); the four
// 0x40-byte vertices on the stack (sp+0x10, +0x50, +0x90, +0xD0) take x / y / z from 0x33E840 / 44 / 48 (x + rect
// width +0x20, y + rect height +0x24 for the far corners, the sizes being ints), u / v from 0x33E838 / 3C (or
// width * 2^-9 / height / 448), w = 1 and colour (0, 0, 0, alpha) as floats. States 0x15, 6, 8 off, 9 = 2, 2 = 3,
// 0x14 = 1, 0xA = 1, 0xB = 5, 1 off; draw(4, vertices, 4); then 0x15, 6, 8 on, 0xA = 5, 0xB = 6. v0 is the last
// call's. 0x140-byte frame: colour bytes at +0, vertices +0x10..+0x10F, return address +0x110, s1 +0x120, s0 +0x130.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1EF500, DrawFadeQuad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x730FD8u;
    const uint32_t rect = arg(ctx, 0);
    Frame f(ctx, 0x140);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x130), s[0]);
    g.st64(f.at(0x138), s[1]);
    g.st64(f.at(0x120), s[2]);
    g.st64(f.at(0x128), s[3]);
    g.st64(f.at(0x110), reg64(ctx, 31));

    const float one = fbits(0x3F800000u);
    const float h = cvtsw(static_cast<int32_t>(g.ld32(rect + 0x24u)));
    const float w = cvtsw(static_cast<int32_t>(g.ld32(rect + 0x20u)));
    g.st8(f.at(2), 0);
    const float vScale = div_s(h, fbits(0x43E00000u));
    g.st8(f.at(1), 0);
    const float uScale = mul_s(w, fbits(0x3B000000u));
    g.st8(f.at(0), 0);
    float alpha = ctx->f[12];
    if (lt_s(alpha, 0.0f))
        alpha = 0.0f;
    if (lt_s(one, alpha))
        alpha = one;
    ctx->f[12] = alpha;
    const int32_t a = cvtws(mul_s(alpha, fbits(0x437F0000u)));
    g.st8(f.at(3), static_cast<uint8_t>(a));
    if ((a & 0xFF) == 0)
        g.st8(f.at(3), 1);

    const float x = g.ldf(0x33E840u), y = g.ldf(0x33E844u), z = g.ldf(0x33E848u);
    const float u = g.ldf(0x33E838u), v = g.ldf(0x33E83Cu);
    const auto colour = [&](uint32_t vtx)
    {
        for (uint32_t i = 0; i < 4; ++i)
            g.stf(vtx + 0x20u + 4u * i, cvtsw(g.ld8(f.at(i))));
    };
    const uint32_t v0 = f.at(0x10), v1 = f.at(0x50), v2 = f.at(0x90), v3 = f.at(0xD0);
    g.stf(v0, x);
    g.stf(v0 + 4u, y);
    g.stf(v0 + 8u, z);
    g.stf(v0 + 0x18u, one);
    g.stf(v0 + 0x10u, u);
    g.stf(v0 + 0x14u, v);
    colour(v0);
    const float y2 = add_s(y, h);
    g.stf(v1, x);
    g.stf(v1 + 0x10u, u);
    g.stf(v1 + 8u, z);
    g.stf(v1 + 4u, y2);
    g.stf(v1 + 0x18u, one);
    g.stf(v1 + 0x14u, vScale);
    colour(v1);
    const float x2 = add_s(x, w);
    g.stf(v2, x2);
    g.stf(v2 + 4u, y);
    g.stf(v2 + 0x14u, v);
    g.stf(v2 + 8u, z);
    g.stf(v2 + 0x18u, one);
    g.stf(v2 + 0x10u, uScale);
    colour(v2);
    g.stf(v3, x2);
    g.stf(v3 + 4u, y2);
    g.stf(v3 + 8u, z);
    g.stf(v3 + 0x18u, one);
    g.stf(v3 + 0x10u, uScale);
    g.stf(v3 + 0x14u, vScale);
    colour(v3);

    setReg64(ctx, 16, kTable);
    setReg64(ctx, 17, v0);
    const auto state = [&](uint32_t which, uint32_t value)
    {
        const uint32_t fn = g.ld32(kTable + 0x10u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {which, value});
    };
    state(0x15u, 0u);
    state(6u, 0u);
    state(8u, 0u);
    state(9u, 2u);
    state(2u, 3u);
    state(0x14u, 1u);
    state(0xAu, 1u);
    state(0xBu, 5u);
    state(1u, 0u);
    const uint32_t draw = g.ld32(kTable + 0x20u);
    setReg(ctx, 2, draw);
    call(rdram, ctx, runtime, draw, {4u, v0, 4u});
    state(0x15u, 1u);
    state(6u, 1u);
    state(8u, 1u);
    state(0xAu, 5u);
    state(0xBu, 6u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x110)));
    retVoid(ctx);
}
