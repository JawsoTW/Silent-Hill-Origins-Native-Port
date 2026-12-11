// 0x1D93D8 Enter339DD0(...): when the count at 0x339DD0 is 0, r = 0x1D9270(...) and, if r is set, 0x1D9038(...);
// else r = 1. Then the count += 1 and r is returned (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D93D8, Enter339DD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t r = 1;
    if (g.ld32(0x339DD0u) == 0)
    {
        call(rdram, ctx, runtime, 0x1D9270u);
        r = reg64(ctx, 2);
        if (r != 0)
        {
            setReg(ctx, 3, g.ld32(0x339DD0u));
            call(rdram, ctx, runtime, 0x1D9038u);
        }
    }
    const uint32_t n = g.ld32(0x339DD0u) + 1u;
    setReg(ctx, 3, n);
    g.st32(0x339DD0u, n);
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
