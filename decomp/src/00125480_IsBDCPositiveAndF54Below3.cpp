// 0x125480 IsBDCPositiveAndF54Below3(obj): 1 if the float obj+0xBDC is above 0 and obj+0xF54 < 3 (signed), else 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x125480, IsBDCPositiveAndF54Below3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0xBDC);
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        return ret(ctx, 0);
    ret(ctx, static_cast<int32_t>(g.ld32(obj + 0xF54)) < 3 ? 1 : 0);
}
