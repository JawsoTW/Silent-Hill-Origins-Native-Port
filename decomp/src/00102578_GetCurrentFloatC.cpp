// 0x102578 GetCurrentFloatC(obj): p = *(obj->+0x198); the float p->+0xC, or 0.0 when p is 0 (f0). Returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102578, GetCurrentFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(g.ld32(arg(ctx, 0) + 0x198));
    ctx->f[0] = p != 0 ? g.ldf(p + 0xC) : 0.0f;
    ret(ctx, p);
}
