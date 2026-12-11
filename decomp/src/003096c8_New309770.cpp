// 0x3096C8 New309770 (a, b, c, d): p = 0x2AD560(a, b, c, d) (an allocation), then 0x309770(p, a, b, c, d); returns p
#include "decomp_d.h"

PS2X_DECOMP(0x3096C8, New309770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    jal(rdram, ctx, runtime, 0x2AD560u);
    const uint64_t p = reg64(ctx, 2);
    setReg64(ctx, 4, p);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    jal(rdram, ctx, runtime, 0x309770u);
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
