// 0x106478 CallIfBit0_106478(a0, flags): when bit 0 of flags is set, func_2022E0 (0x2022E0)(a0, 1); a1 is
// left as flags & 1 either way
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106478, CallIfBit0_106478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
