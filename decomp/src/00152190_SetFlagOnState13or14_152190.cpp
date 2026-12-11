// 0x152190 SetFlagOnState13or14_152190(unused, state): SetFlag_339B60_1D2D10 (0x1D2D10) when state->+0 is 13
// or 14; returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152190, SetFlagOnState13or14_152190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t code = g.ld32(arg(ctx, 1));
    if (code - 13u < 2u)
        call(rdram, ctx, runtime, 0x1D2D10u);
    ret(ctx, 0);
}
