// 0x167328 SetFloat54AtMost1(obj, f12): the float obj+0x54 = f12, at most 1.0 (f0 = 1.0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x167328, SetFloat54AtMost1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = 1.0f;
    if (setCC(ctx, FPU_C_LT_S(1.0f, ctx->f[12])))
        ctx->f[12] = 1.0f;
    g.stf(arg(ctx, 0) + 0x54, ctx->f[12]);
    retVoid(ctx);
}
