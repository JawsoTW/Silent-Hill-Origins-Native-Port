// 0x212248 Call1D7F70Swap(a, b, n): 0x1D7F70(b, a, n * 128).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212248, Call1D7F70Swap, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 6, arg(ctx, 2) << 7);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x1D7F70u);
    retVoid(ctx);
}
