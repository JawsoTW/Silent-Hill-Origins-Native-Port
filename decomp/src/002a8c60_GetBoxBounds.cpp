// 0x2A8C60 GetBoxBounds (obj, m, unused, box): with half-sizes h = obj->+0x40 and r = obj->+0x4C: with a matrix m, each axis' extent is
// |m row 2 entry| * h + r around the position m->+0x30.. (box max at +0, min at +0x10); without one, {r, r, h + r} around 0;
// returns box
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8C60, GetBoxBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), m = arg(ctx, 1), box = arg(ctx, 3);
    if (reg64(ctx, 5) != 0)
    {
        const float h = g.ldf(obj + 0x40);
        const float ex = add_s(mul_s(abs_s(g.ldf(m + 0x20)), h), g.ldf(obj + 0x4C));
        const float r = g.ldf(obj + 0x4C);
        const float ey = add_s(mul_s(abs_s(g.ldf(m + 0x24)), h), r);
        const float ez = add_s(mul_s(abs_s(g.ldf(m + 0x28)), h), r);
        g.stf(box + 0, add_s(g.ldf(m + 0x30), ex));
        g.stf(box + 4, add_s(g.ldf(m + 0x34), ey));
        g.stf(box + 8, add_s(g.ldf(m + 0x38), ez));
        g.stf(box + 0x10, sub_s(g.ldf(m + 0x30), ex));
        g.stf(box + 0x14, sub_s(g.ldf(m + 0x34), ey));
        ctx->f[0] = sub_s(g.ldf(m + 0x38), ez);
        g.stf(box + 0x18, ctx->f[0]);
    }
    else
    {
        const float rx = g.ldf(obj + 0x4C);
        g.stf(box + 0, rx);
        const float ry = g.ldf(obj + 0x4C);
        g.stf(box + 4, ry);
        const float rz = g.ldf(obj + 0x4C);
        const float ez = add_s(g.ldf(obj + 0x40), rz);
        g.stf(box + 8, ez);
        g.stf(box + 0x10, neg_s(rx));
        ctx->f[0] = neg_s(ez);
        g.stf(box + 0x14, neg_s(ry));
        g.stf(box + 0x18, ctx->f[0]);
    }
    setReg64(ctx, 2, reg64(ctx, 7));
    retVoid(ctx);
}
