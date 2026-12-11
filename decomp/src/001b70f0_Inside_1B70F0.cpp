// 0x1B70F0 Inside_1B70F0(pt {x, y}, rect {x, y, w, h}): 1 when pt lies strictly inside rect, else 0 (and 0 for no
// rect).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B70F0, Inside_1B70F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pt = arg(ctx, 0), rect = arg(ctx, 1);
    setReg(ctx, 2, 0);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t axis = 0; axis < 2; ++axis)
    {
        const float p = g.ldf(pt + axis * 4u), lo = g.ldf(rect + axis * 4u);
        ctx->f[2] = p;
        ctx->f[1] = lo;
        if (!FPU_C_OLT_S(lo, p))
        {
            retVoid(ctx);
            return;
        }
        ctx->f[0] = FPU_ADD_S(lo, g.ldf(rect + 8u + axis * 4u));
        if (!FPU_C_OLT_S(p, ctx->f[0]))
        {
            retVoid(ctx);
            return;
        }
    }
    ret(ctx, 1);
}
