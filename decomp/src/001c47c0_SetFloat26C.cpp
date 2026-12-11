// 0x1C47C0 SetFloat26C(obj, value): the float at obj+0x26C = value (f12).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C47C0, SetFloat26C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    stf(rdram, arg(ctx, 0) + 0x26Cu, ctx->f[12]);
    retVoid(ctx);
}
