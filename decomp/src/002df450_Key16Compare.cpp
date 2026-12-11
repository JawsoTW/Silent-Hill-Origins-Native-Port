// 0x2DF450 Key16Compare (a, b): 0 when a and b are the same pointer, else memcmp(a, b, 16)
// (the pointer test is on the whole 64-bit registers, as the game's beq)
#include "decomp_d.h"

PS2X_DECOMP(0x2DF450, Key16Compare, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    if (reg64(ctx, 4) == reg64(ctx, 5))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x312364u, {arg(ctx, 0), arg(ctx, 1), 0x10u});
    retVoid(ctx);
}
