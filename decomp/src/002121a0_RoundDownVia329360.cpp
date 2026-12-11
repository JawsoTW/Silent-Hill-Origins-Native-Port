// 0x2121A0 RoundDownVia329360(a, b): x = a - 1 + b; returns x - 0x329360(x) (64-bit, as the game's daddu/dsubu).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2121A0, RoundDownVia329360, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4) - 1u + reg64(ctx, 5);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x329360u);
    setReg64(ctx, 2, x - reg64(ctx, 2));
    retVoid(ctx);
}
