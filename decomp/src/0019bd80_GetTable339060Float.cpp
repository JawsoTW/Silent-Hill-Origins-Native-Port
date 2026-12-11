// 0x19BD80 GetTable339060Float(value): float value (the second argument) of the table at 0x339060 (f0); returns the
// table address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BD80, GetTable339060Float, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    ctx->f[0] = g.ldf(0x339060u + (value << 2));
    ret(ctx, 0x339060u);
}
