// 0x2E9EF8 GetStreamProgress (dev, unused, info): info->+8 = the played count dev->+0xF5C, or with mode 1 (info->+0xC) that over the total
// +0xF4C as a float (0 when there is no total); info->+0 = dev->+0xF54, or the buffer dev + 0xF64 / + 0xFE4 for kind 1 / 2
// (info->+4); returns dev
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E9EF8, GetStreamProgress, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dev = arg(ctx, 0), info = arg(ctx, 2);
    const uint32_t played = g.ld32(dev + 0xF5C);
    const uint32_t mode = g.ld32(info + 0xC);
    g.st32(info + 8, played);
    if (mode == 1)
    {
        const uint32_t total = g.ld32(dev + 0xF4C);
        if (total == 0)
            g.st32(info + 8, 0);
        else
        {
            float p, t;
            if (static_cast<int32_t>(played) >= 0)
                p = cvtsw(static_cast<int32_t>(played));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((played >> 1) | (played & 1u)));
                p = add_s(half, half);
            }
            if (static_cast<int32_t>(total) >= 0)
                t = cvtsw(static_cast<int32_t>(total));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((total >> 1) | (total & 1u)));
                t = add_s(half, half);
            }
            ctx->f[0] = div_s(p, t);
            g.stf(info + 8, ctx->f[0]);
        }
    }
    const uint32_t pos = g.ld32(dev + 0xF54);
    const uint32_t kind = g.ld32(info + 4);
    g.st32(info, pos);
    if (kind == 1)
        g.st32(info, dev + 0xF64);
    else if (kind == 2)
        g.st32(info, dev + 0xFE4);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
