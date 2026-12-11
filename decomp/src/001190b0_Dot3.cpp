// 0x1190B0 Dot3(obj, p): the dot product of the 3-float vectors obj and p (in f0), added up in the original's order.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1190B0, Dot3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = FPU_MUL_S(g.ldf(obj), g.ldf(p));
    const float t2 = FPU_MUL_S(g.ldf(obj + 4), g.ldf(p + 4));
    const float t3 = FPU_MUL_S(g.ldf(obj + 8), g.ldf(p + 8));
    const float t4 = FPU_ADD_S(t1, t2);
    const float t5 = FPU_ADD_S(t4, t3);
    ctx->f[0] = t5;
    retVoid(ctx);
}
