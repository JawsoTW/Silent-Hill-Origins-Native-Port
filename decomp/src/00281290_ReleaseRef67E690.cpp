// 0x281290 ReleaseRef67E690(x): counts down the users at 0x67E694 (0x67E690 + 4), running 0x281838() at 0; then
// unlinks the entry at 0x67E698 when there is one (0x24C418) and clears it; returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281290, ReleaseRef67E690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBlock = 0x67E690u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(kBlock + 4u) - 1u;
    g.st32(kBlock + 4u, count);
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x281838u);
    const uint32_t entry = g.ld32(kBlock + 8u);
    setReg(ctx, 4, entry);
    setReg(ctx, 2, x);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(kBlock + 8u, 0);
    }
    return ret(ctx, x);
}
