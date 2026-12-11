// 0x2625E0 BoxOutsidePlanes(box, result): *result = 2, then for each of the 6 planes (20 bytes each: normal, d,
// three selector bytes at +0x10..0x12) from (*0x730FC8 + *0x6B4170 + 0x60): picks per axis the max or min corner of
// the box (corners at box+0x60 and box+0x6C, 12 bytes apart: selector 0 picks +0x6C) and stops with *result = 1 at
// the first plane where normal . corner - d > 0. f0 = the last plane value.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2625E0, BoxOutsidePlanes, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), result = arg(ctx, 1);
    g.st32(result, 2);
    uint32_t plane = g.ld32(0x730FC8u) + g.ld32(0x6B4170u) + 0x60;
    float d = 0.0f;
    for (int i = 0; i < 6; ++i, plane += 0x14)
    {
        const float x = g.ldf(box + (1 - g.ld8(plane + 0x10)) * 12 + 0x60);
        const float y = g.ldf(box + (1 - g.ld8(plane + 0x11)) * 12 + 0x64);
        const float z = g.ldf(box + (1 - g.ld8(plane + 0x12)) * 12 + 0x68);
        d = sub_s(add_s(add_s(mul_s(x, g.ldf(plane)), mul_s(y, g.ldf(plane + 4))), mul_s(z, g.ldf(plane + 8))),
                g.ldf(plane + 0xC));
        if (lt_s(0.0f, d))
        {
            g.st32(result, 1);
            break;
        }
    }
    ctx->f[0] = d;
    retVoid(ctx);
}
