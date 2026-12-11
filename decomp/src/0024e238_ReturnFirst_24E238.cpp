// 0x24E238 ReturnFirst_24E238(x): returns x unchanged (all 64 bits); a plugin callback with nothing to do.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E238, ReturnFirst_24E238, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
