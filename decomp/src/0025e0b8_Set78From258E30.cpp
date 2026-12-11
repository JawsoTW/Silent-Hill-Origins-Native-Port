// 0x25E0B8 Set78From258E30(obj, unused, sector): sector+0x78 = 0x258E30(obj, d, d + 0x10) with d = 0x25C620(sector);
// returns obj when that is non-zero, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E0B8, Set78From258E30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), sector = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x25C620u, {sector});
    const uint64_t d = reg64(ctx, 2);
    setReg64(ctx, 5, d);
    setReg(ctx, 4, obj);
    setReg(ctx, 6, static_cast<uint32_t>(d) + 0x10u);
    call(rdram, ctx, runtime, 0x258E30u);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(sector + 0x78u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
