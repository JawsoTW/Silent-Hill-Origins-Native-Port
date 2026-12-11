// 0x2A90F0 GetSphereBounds (obj, centre, unused, box): r = obj->+0x4C; box max (+0) = centre->+0x30.. + r and min (+0x10) = centre - r;
// with no centre, max = {r, r, r} and min = {-r, -r, -r}; returns box
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A90F0, GetSphereBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), centre = arg(ctx, 1), box = arg(ctx, 3);
    const float r = g.ldf(obj + 0x4C);
    const uint32_t tmp = reg(ctx, 29) - 0x10; // the game builds {r, r, r} in its stack frame
    g.stf(tmp + 0, r);
    g.stf(tmp + 4, r);
    g.stf(tmp + 8, r);
    if (reg64(ctx, 5) != 0)
    {
        g.stf(box + 0, add_s(g.ldf(centre + 0x30), r));
        g.stf(box + 4, add_s(g.ldf(centre + 0x34), r));
        g.stf(box + 8, add_s(g.ldf(centre + 0x38), r));
        g.stf(box + 0x10, sub_s(g.ldf(centre + 0x30), r));
        ctx->f[0] = sub_s(g.ldf(centre + 0x34), r);
        g.stf(box + 0x14, ctx->f[0]);
        g.stf(box + 0x18, sub_s(g.ldf(centre + 0x38), r));
    }
    else
    {
        const uint64_t xy = g.ldu64(tmp);
        const uint32_t z = g.ld32(tmp + 8);
        g.stu64(box, xy);
        g.st32(box + 8, z);
        ctx->f[0] = neg_s(r);
        g.stf(box + 0x18, ctx->f[0]);
        g.stf(box + 0x10, ctx->f[0]);
        g.stf(box + 0x14, ctx->f[0]);
    }
    setReg64(ctx, 2, reg64(ctx, 7));
    retVoid(ctx);
}
