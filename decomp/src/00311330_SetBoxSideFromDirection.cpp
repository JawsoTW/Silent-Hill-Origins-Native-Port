// 0x311330 SetBoxSideFromDirection (obj, dir, -, box): box = the empty box (+0..8 = the big value at 0x6B3DF0, +0x10..0x18 = minus it); then the
// first axis of dir+0x20 beyond the threshold gp-0x7CA0 (either way) sets that one side to dir+0x30's coordinate plus or
// minus obj's radius +0x4C; without dir, box+8 = the radius; returns box
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x311330, SetBoxSideFromDirection, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), box = arg(ctx, 3), gp = reg(ctx, 28);
    const uint64_t dir64 = reg64(ctx, 5);
    const uint32_t dir = static_cast<uint32_t>(dir64);
    const float radius = g.ldf(obj + 0x4C), big = g.ldf(0x6B3DF0u);
    g.stf(box, big);
    g.stf(box + 4, big);
    g.stf(box + 8, big);
    float f0 = neg_s(big);
    g.stf(box + 0x18, f0);
    g.stf(box + 0x10, f0);
    g.stf(box + 0x14, f0);
    if (dir64 == 0)
        g.stf(box + 8, radius);
    else
    {
        const float limit = g.ldf(gp - 0x7CA0);
        for (uint32_t axis = 0; axis < 3; axis++)
        {
            f0 = g.ldf(dir + 0x20 + axis * 4);
            if (lt_s(limit, f0))
            {
                f0 = add_s(g.ldf(dir + 0x30 + axis * 4), radius);
                g.stf(box + axis * 4, f0); // the high side
                break;
            }
            if (lt_s(f0, neg_s(limit)))
            {
                f0 = sub_s(g.ldf(dir + 0x30 + axis * 4), radius);
                g.stf(box + 0x10 + axis * 4, f0); // the low side
                break;
            }
        }
    }
    ctx->f[0] = f0;
    setReg64(ctx, 2, reg64(ctx, 7));
    retVoid(ctx);
}
