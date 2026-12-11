// 0x1017A0 ReturnFloat0_1017A0(): returns 0.0 in f0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1017A0, ReturnFloat0_1017A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
