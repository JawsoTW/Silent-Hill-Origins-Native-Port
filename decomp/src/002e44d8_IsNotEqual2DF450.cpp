// 0x2E44D8 IsNotEqual2DF450 (unused, &a, b): 1 if 0x2DF450(*a, b) returns 0, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E44D8, IsNotEqual2DF450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(arg(ctx, 1)), arg(ctx, 2)}) == 0 ? 1u : 0u);
}
