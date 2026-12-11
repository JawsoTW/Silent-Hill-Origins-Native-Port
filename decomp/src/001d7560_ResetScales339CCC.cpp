// 0x1D7560 ResetScales339CCC(): the floats at 0x339CDC, 0x339CD0 and 0x339CCC = 1.0 (v0 keeps the upper half of the
// address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7560, ResetScales339CCC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x339CDCu, 1.0f);
    g.stf(0x339CD0u, 1.0f);
    g.stf(0x339CCCu, 1.0f);
    ctx->f[0] = 1.0f;
    ret(ctx, 0x340000u);
}
