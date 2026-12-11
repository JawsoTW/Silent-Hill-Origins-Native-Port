// 0x212180 Call328AE0SumMinus1(a, b): 0x328AE0(a + b - 1) (64-bit add, as the game's daddu).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212180, Call328AE0SumMinus1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 4) + reg64(ctx, 5) - 1u);
    call(rdram, ctx, runtime, 0x328AE0u);
    retVoid(ctx);
}
