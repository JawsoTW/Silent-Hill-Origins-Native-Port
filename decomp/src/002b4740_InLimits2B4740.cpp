// 0x2B4740 InLimits2B4740 (obj): 0 for no obj; else with lim = 0x24B4B8(sp buffer {x, y}) (both gp-0x7ECC when it returns 0):
// 1 when obj's low 4 bits are 0 and neither x < 0x24B220(obj) nor y < 0x24B188(obj) (floats in f0), else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2B4740, InLimits2B4740, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    if (jal(rdram, ctx, runtime, 0x24B4B8u, {sp}) == 0)
    {
        const float lim = g.ldf(reg(ctx, 28) - 0x7ECC);
        ctx->f[0] = lim;
        g.stf(sp, lim);
        g.stf(sp + 4, lim);
    }
    uint32_t r = (obj & 0xFu) == 0 ? 1u : 0u;
    for (uint32_t k = 0; k < 2; ++k)
    {
        jal(rdram, ctx, runtime, k == 0 ? 0x24B220u : 0x24B188u, {obj});
        ctx->f[1] = g.ldf(sp + k * 4);
        const bool lt = ctx->f[1] < ctx->f[0];
        ctx->fcr31 = lt ? (ctx->fcr31 | 0x800000u) : (ctx->fcr31 & ~0x800000u);
        if (lt)
            r = 0;
    }
    ret(ctx, r);
}
