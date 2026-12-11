// 0x102540 GetFloat4Of19C(obj): the float +4 of obj->+0x19C (f0, returns obj->+0x19C) when obj+0xF0 and obj+0x2A4 are
// set, else 0.0 (returns 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102540, GetFloat4Of19C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xF0) == 0 || g.ld32(obj + 0x2A4) == 0)
    {
        ctx->f[0] = 0.0f;
        return ret(ctx, 0);
    }
    const uint32_t p = g.ld32(obj + 0x19C);
    ctx->f[0] = g.ldf(p + 4);
    ret(ctx, p);
}
