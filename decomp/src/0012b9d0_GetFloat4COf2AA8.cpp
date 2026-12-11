// 0x12B9D0 GetFloat4COf2AA8(obj): the float +0x4C of obj->+0x2AA8 (f0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B9D0, GetFloat4COf2AA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x2AA8);
    ctx->f[0] = g.ldf(t1 + 0x4C);
    ret(ctx, t1);
}
