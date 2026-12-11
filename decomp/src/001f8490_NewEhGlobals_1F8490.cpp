// 0x1F8490 NewEhGlobals_1F8490(): p = 0x3151C8 (Malloc)(0x18); when that fails, calls 0x1F8430 (the
// out-of-memory path); then clears the 0x18 bytes (0x3124F4 memset(p, 0, 0x18)), sets p+4 = p + 0x10 and
// returns p. 0x20-byte frame: s0 +0, ra +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8490, NewEhGlobals_1F8490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x0u, reg64(ctx, 16));
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t p = call(rdram, ctx, runtime, 0x3151C8u, {0x18u});
    setReg64(ctx, 16, reg64(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 16));
    if (p == 0)
    {
        call(rdram, ctx, runtime, 0x1F8430u);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {p, 0u, 0x18u});
    setReg(ctx, 3, p + 0x10u);
    setReg64(ctx, 2, reg64(ctx, 16));
    g.st32(p + 4u, p + 0x10u);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    setReg64(ctx, 16, g.ld64(sp + 0x0u));
    retVoid(ctx);
}
