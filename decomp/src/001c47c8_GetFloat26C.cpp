// 0x1C47C8 GetFloat26C(obj): returns the float at obj+0x26C (in f0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C47C8, GetFloat26C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    ctx->f[0] = ldf(rdram, arg(ctx, 0) + 0x26Cu);
    retVoid(ctx);
}
