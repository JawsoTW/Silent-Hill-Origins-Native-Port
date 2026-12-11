// 0x2AAC40 GetBoxInertia (shape, out, center): the shape's box from 0x2A9F80(shape, 0, 1, &box); its size grown by the margin
// (times gp-0x7F3C, plus shape->+0x4C) gives the box inertia terms (sums of squared sides times gp-0x7F38) in out+0,
// +4, +8 (out+0xC..+0x14 cleared, +0x18 = 1), center = the box's middle; returns f0 = 8 * the product of the grown
// sides (0 when there is no box)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AAC40, GetBoxInertia, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 1), center = arg(ctx, 2);
    const uint32_t box = frame.at(0);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    setReg(ctx, 7, box);
    jal(rdram, ctx, runtime, 0x2A9F80u);
    if (reg64(ctx, 2) == 0)
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    const float lx = g.ldf(box + 0x10), ly = g.ldf(box + 0x14), lz = g.ldf(box + 0x18);
    const float ex = sub_s(g.ldf(box), lx), ey = sub_s(g.ldf(box + 4), ly), ez = sub_s(g.ldf(box + 8), lz);
    const float k = g.ldf(0x6BB070u - 0x7F3Cu), margin = g.ldf(shape + 0x4C);
    const float a = add_s(mul_s(ex, k), margin), b = add_s(mul_s(ey, k), margin), c = add_s(mul_s(ez, k), margin);
    g.st32(out + 0xC, 0);
    g.stf(out + 0x18, fbits(0x3F800000u));
    g.st32(out + 0x10, 0);
    g.st32(out + 0x14, 0);
    const float half = fbits(0x3F000000u), scale = g.ldf(0x6BB070u - 0x7F38u);
    const float a2 = mul_s(a, a), b2 = mul_s(b, b), c2 = mul_s(c, c);
    g.stf(out + 8, mul_s(add_s(a2, b2), scale));
    g.stf(out, mul_s(add_s(b2, c2), scale));
    g.stf(out + 4, mul_s(add_s(c2, a2), scale));
    g.stf(center, add_s(lx, mul_s(ex, half)));
    g.stf(center + 4, add_s(ly, mul_s(ey, half)));
    g.stf(center + 8, add_s(lz, mul_s(ez, half)));
    ctx->f[0] = mul_s(mul_s(a, mul_s(b, fbits(0x41000000u))), c);
    retVoid(ctx);
}
