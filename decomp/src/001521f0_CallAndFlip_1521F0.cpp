// 0x1521F0 CallAndFlip_1521F0(...): func_1D2D28 (0x1D2D28) with the same arguments; returns its result
// with bit 0 flipped (the whole 64-bit v0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1521F0, CallAndFlip_1521F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D2D28u);
    setReg64(ctx, 2, reg64(ctx, 2) ^ 1u);
    retVoid(ctx);
}
