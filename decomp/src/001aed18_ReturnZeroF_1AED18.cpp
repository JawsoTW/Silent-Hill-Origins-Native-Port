// 0x1AED18 ReturnZeroF_1AED18(): returns 0.0f in f0 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AED18, ReturnZeroF_1AED18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
