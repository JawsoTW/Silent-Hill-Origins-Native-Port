// 0x2AA240 GetExtentAlong (obj, dir, &max, &min): the support point obj's class (+0x5C) +0x14 slot (obj, dir, &p) gives in dir and in -dir;
// max = p . dir for the first and min = p . dir for the second; 1 when both were found, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA240, GetExtentAlong, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), dir = arg(ctx, 1), maxOut = arg(ctx, 3), minOut = arg(ctx, 2);
    Frame frame(ctx, 0x70);
    const uint32_t p = frame.at(0), back = frame.at(0x10);
    for (int side = 0; side < 2; ++side)
    {
        if (side == 1)
        {
            const float nx = neg_s(g.ldf(dir)), ny = neg_s(g.ldf(dir + 4)), nz = neg_s(g.ldf(dir + 8));
            g.stf(back, nx);
            g.stf(back + 4, ny);
            g.stf(back + 8, nz);
            setReg64(ctx, 4, obj64);
            setReg(ctx, 5, back);
        }
        setReg(ctx, 6, p);
        jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0x14));
        ctx->f[0] = g.ldf(p);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = add_s(add_s(mul_s(g.ldf(p), g.ldf(dir)), mul_s(g.ldf(p + 4), g.ldf(dir + 4))), mul_s(g.ldf(p + 8), g.ldf(dir + 8)));
        g.stf(side == 0 ? maxOut : minOut, ctx->f[0]);
    }
    ret(ctx, 1);
}
