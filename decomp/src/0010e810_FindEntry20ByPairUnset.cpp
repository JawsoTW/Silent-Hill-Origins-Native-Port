// 0x10E810 FindEntry20ByPairUnset(obj, key): the first of the 64 0x2C-byte entries from obj+0x20 whose +4 and +8 are
// key->+4 and +8 and whose float +0xC is 0, or 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10E810, FindEntry20ByPairUnset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    const uint32_t k1 = g.ld32(key + 4);
    uint32_t e = arg(ctx, 0) + 0x20;
    ctx->f[1] = 0.0f;
    for (int i = 0; i < 64; ++i, e += 0x2C)
    {
        if (g.ld32(e + 4) != k1 || g.ld32(e + 8) != g.ld32(key + 8))
            continue;
        ctx->f[0] = g.ldf(e + 0xC);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[1])))
            return ret(ctx, e);
    }
    ret(ctx, 0);
}
