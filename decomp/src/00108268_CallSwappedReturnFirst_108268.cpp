// 0x108268 CallSwappedReturnFirst_108268(a, b): func_107DE0 (0x107DE0)(b, a); returns a
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108268, CallSwappedReturnFirst_108268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x107DE0u);
    setReg64(ctx, 2, a);
    retVoid(ctx);
}
