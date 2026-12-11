// 0x1A89F8 ReturnZeroF_1A89F8(): returns 0.0f in f0 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A89F8, ReturnZeroF_1A89F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
