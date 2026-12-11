// 0x228978 AverageRampColor(ramp, from, to, row, out): the average RGBA colour (0..1 floats) of texels from..to
// (16.16 fixed point) of row (16.16, whole part used) of the ramp image {row stride +0x10, pixels +0x14, 4 bytes
// each}: the first and last texels weighted by how much of them is covered, the ones between by 1, the sum divided
// by the width (to - from). Same order of stores to out as the original. f0 = the average red.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x228978, AverageRampColor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ramp = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), out = arg(ctx, 4);
    const float k = fbits(0x3B808081u), fix = fbits(0x37800000u); // 1/255, 1/65536
    const int32_t first = static_cast<int32_t>(from) >> 16, last = static_cast<int32_t>(to) >> 16;
    const uint32_t rowOff = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 3)) >> 16) * g.ld32(ramp + 0x10);
    uint32_t p = g.ld32(ramp + 0x14) + rowOff + (static_cast<uint32_t>(first) << 2);
    const float width = mul_s(cvtsw(static_cast<int32_t>(to - from)), fix);
    auto texel = [&](uint32_t at, float c[4])
    {
        for (uint32_t i = 0; i < 4; ++i)
            c[i] = mul_s(cvtsw(g.ld8(at + i)), k);
    };
    auto storeWeighted = [&](const float c[4], float w) // c * w; stores in the original's order (0, 3, 1, 2)
    {
        g.stf(out, mul_s(c[0], w));
        g.stf(out + 0xC, mul_s(c[3], w));
        g.stf(out + 4, mul_s(c[1], w));
        g.stf(out + 8, mul_s(c[2], w));
    };
    auto addTo = [&](const float c[4])
    {
        const float s0 = add_s(g.ldf(out), c[0]), s1 = add_s(g.ldf(out + 4), c[1]), s2 = add_s(g.ldf(out + 8), c[2]),
                    s3 = add_s(g.ldf(out + 0xC), c[3]);
        g.stf(out, s0);
        g.stf(out + 4, s1);
        g.stf(out + 8, s2);
        g.stf(out + 0xC, s3);
    };
    float c[4];
    uint32_t v0;
    for (uint32_t i = 0; i < 3; ++i) // the first texel: each byte read after the last store
    {
        c[i] = mul_s(cvtsw(g.ld8(p + i)), k);
        g.stf(out + i * 4, c[i]);
    }
    c[3] = mul_s(cvtsw(g.ld8(p + 3)), k);
    if (first == last)
    {
        v0 = g.ld8(p + 3);
        storeWeighted(c, width);
    }
    else
    {
        uint32_t pos = static_cast<uint32_t>(first + 1) << 16;
        storeWeighted(c, mul_s(cvtsw(static_cast<int32_t>(pos - from)), fix));
        p += 4;
        for (; (static_cast<int32_t>(pos) >> 16) != last; pos += 0x10000, p += 4)
        {
            texel(p, c);
            addTo(c);
        }
        texel(p, c);
        v0 = to - pos;
        const float w = mul_s(cvtsw(static_cast<int32_t>(v0)), fix);
        for (float &x : c)
            x = mul_s(x, w);
        addTo(c);
    }
    const float inv = div_s(1.0f, width);
    const float r = mul_s(g.ldf(out), inv), gg = mul_s(g.ldf(out + 4), inv), b = mul_s(g.ldf(out + 8), inv),
                a = mul_s(g.ldf(out + 0xC), inv);
    g.stf(out, r);
    g.stf(out + 4, gg);
    g.stf(out + 8, b);
    g.stf(out + 0xC, a);
    ctx->f[0] = r;
    setReg64(ctx, 2, sext(v0));
    ctx->pc = reg(ctx, 31);
}
