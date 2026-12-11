// 0x21B2D8 Alloc5_5C02C0(): r = the function pointer at 0x7310E0 called with (word at 0x5C02C0, 5);
// r {+4, +8, +0xC, +0x14} = 0; returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B2D8, Alloc5_5C02C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310E0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, fn, {g.ld32(0x5C02C0u), 5u});
    const uint32_t r = reg(ctx, 2);
    g.st32(r + 0xCu, 0);
    g.st32(r + 8u, 0);
    g.st32(r + 4u, 0);
    g.st32(r + 0x14u, 0);
    retVoid(ctx);
}
