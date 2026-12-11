// 0x12B9E0 ReturnFloat1_12B9E0(): returns 1.0 in f0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B9E0, ReturnFloat1_12B9E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 1.0f;
    retVoid(ctx);
}
