// 0x107B68 GetFloat28_107B68(obj): the float at +0x28 of the object (in f0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107B68, GetFloat28_107B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x28);
    retVoid(ctx);
}
