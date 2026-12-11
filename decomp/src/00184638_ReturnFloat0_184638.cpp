// 0x184638 ReturnFloat0_184638(): returns 0.0 in f0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x184638, ReturnFloat0_184638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
