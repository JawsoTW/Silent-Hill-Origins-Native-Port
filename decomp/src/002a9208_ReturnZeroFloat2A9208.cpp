// 0x2A9208 ReturnZeroFloat2A9208 (): an empty float handler: f0 = 0.0, v0 untouched
#include "decomp_d.h"

PS2X_DECOMP(0x2A9208, ReturnZeroFloat2A9208, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
