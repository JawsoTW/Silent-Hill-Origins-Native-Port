// 0x2766C0 ReleaseCurrent706C(x): clears the word at gp - 0x784C; if there is an object at gp - 0x706C, unlinks it
// (0x24C418) and clears that too; returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2766C0, ReleaseCurrent706C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t current = g.ld32(gp - 0x706Cu);
    setReg(ctx, 2, current);
    g.st32(gp - 0x784Cu, 0);
    if (current != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {current});
        g.st32(gp - 0x706Cu, 0);
    }
    return ret(ctx, x);
}
