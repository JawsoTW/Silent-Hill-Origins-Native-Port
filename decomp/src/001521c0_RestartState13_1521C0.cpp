// 0x1521C0 RestartState13_1521C0(...): func_1D2CC0 (0x1D2CC0), then StartState13_339B5C_1D3098
// (0x1D3098)(SetFlagOnState13or14_152190 (0x152190), 0); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1521C0, RestartState13_1521C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D2CC0u);
    call(rdram, ctx, runtime, 0x1D3098u, {0x152190u, 0});
    ret(ctx, 1);
}
