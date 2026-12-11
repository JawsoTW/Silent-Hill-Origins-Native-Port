// 0x178A68 SetFlag33849C(obj, kind): returns obj+0xCC when it is set; else the word at 0x33849C = 0x100 (returned).
// Leftovers of the original: for kind 0 / 1 (whole register) f0 = 800.0 / 500.0, compared with the float obj+0x12C to
// no effect.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x178A68, SetFlag33849C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t v = g.ld32(obj + 0xCC);
    if (v != 0)
        return ret(ctx, v);
    ctx->f[1] = g.ldf(obj + 0x12C);
    if (reg64(ctx, 5) == 0)
    {
        ctx->f[0] = 800.0f;
        setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0]));
    }
    else if (reg64(ctx, 5) == 1)
    {
        ctx->f[0] = 500.0f;
        setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0]));
    }
    g.st32(0x33849Cu, 0x100);
    ret(ctx, 0x100);
}
