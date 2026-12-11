// 0x21AAF8 NegateVec4(v): negates the 4 floats at v (f0 = the last one).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x21AAF8, NegateVec4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    float x[4];
    for (uint32_t k = 0; k < 4; ++k)
        x[k] = FPU_NEG_S(g.ldf(v + k * 4u));
    for (uint32_t k = 0; k < 4; ++k)
        g.stf(v + k * 4u, x[k]);
    ctx->f[0] = x[3];
    retVoid(ctx);
}
