// 0x25DF28 Set54From258E30(obj, unused, sector): sector+0x54 = 0x258E30(obj, sector, sector + 0x20); returns obj
// when that is non-zero, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25DF28, Set54From258E30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), sector = arg(ctx, 2);
    setReg(ctx, 5, sector);
    setReg(ctx, 6, sector + 0x20u);
    call(rdram, ctx, runtime, 0x258E30u);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(sector + 0x54u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
