// 0x2D98D0 InitChannelPool(): empties the channel list at gp-0x7040 (next / prev both pointing at itself) and makes
// the pool 0x707BF8 of 0x18-byte entries (0x2E09C0(0x18, 0x40, 0x40, 0, pool, 0x4080B)). Only when that works is
// the system marked started (gp-0x74B0 = 1) and 1 returned; else 0.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2D98C0 starts with four dead
// instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D98D0, InitChannelPool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t gp = reg(ctx, 28), list = gp - 0x7040u;
    g.st32(gp - 0x703Cu, list);
    g.st32(list, list);
    setReg(ctx, 4, 0x18);
    setReg(ctx, 5, 0x40);
    setReg(ctx, 6, 0x40);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x707BF8u);
    setReg(ctx, 9, 0x4080Bu);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(gp - 0x74B0u, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
