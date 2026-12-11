// 0x24E228 ReturnFirst_24E228(x): returns x unchanged (all 64 bits); a plugin callback with nothing to do.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E228, ReturnFirst_24E228, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
