// 0x2A8418 GetProjectedExtent (obj, dir, &min, &max): r = obj.size (+0x40..+0x48) dotted with |dir| per axis; max = r, min = -r;
// returns 1, f0 = r
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8418, GetProjectedExtent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const float x = abs_s(g.ldf(dir)), y = abs_s(g.ldf(dir + 4)), z = abs_s(g.ldf(dir + 8));
    const float r = add_s(add_s(mul_s(g.ldf(obj + 0x40), x), mul_s(g.ldf(obj + 0x44), y)), mul_s(g.ldf(obj + 0x48), z));
    ctx->f[0] = r;
    g.stf(arg(ctx, 3), r);
    g.stf(arg(ctx, 2), neg_s(r));
    ret(ctx, 1);
}
