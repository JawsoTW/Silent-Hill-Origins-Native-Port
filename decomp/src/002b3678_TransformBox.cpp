// 0x2B3678 TransformBox (out, box, m): the box (+0 high corner, +0x10 low corner) moved by the 4x4 matrix m (rows of 16 bytes,
// translation +0x30) as a new axis-aligned box: centre times m plus the translation, half size spread over the absolute
// matrix entries; out +0 = centre + half, +0x10 = centre - half (f0 is left as the low x)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B3678, TransformBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), box = arg(ctx, 1), m = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float half = fbits(0x3F000000u);
    float h[3], c[3];
    for (int i = 0; i < 3; ++i)
    {
        const float hi = ld(box + 4 * i), lo = ld(box + 0x10 + 4 * i);
        h[i] = mul_s(sub_s(hi, lo), half);
        c[i] = mul_s(add_s(hi, lo), half);
    }
    float e[3], p[3];
    for (int j = 0; j < 3; ++j) // column j of m
    {
        const auto at = [&](int row) { return ld(m + 0x10 * row + 4 * j); };
        e[j] = add_s(add_s(mul_s(h[0], abs_s(at(0))), mul_s(h[1], abs_s(at(1)))), mul_s(h[2], abs_s(at(2))));
        p[j] = add_s(add_s(add_s(mul_s(c[0], at(0)), mul_s(c[1], at(1))), mul_s(c[2], at(2))), at(3));
    }
    for (int j = 0; j < 3; ++j)
        st(out + 0x10 + 4 * j, sub_s(p[j], e[j]));
    for (int j = 0; j < 3; ++j)
        st(out + 4 * j, add_s(p[j], e[j]));
    ctx->f[0] = sub_s(p[0], e[0]);
    retVoid(ctx);
}
