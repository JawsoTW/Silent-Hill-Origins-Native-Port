// 0x24FBC0 Release6B41A4(x): if the word at 0x6B41A4 is set, frees it (0x24C418) and clears it. Returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24FBC0, Release6B41A4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t obj = g.ld32(0x6B41A4u);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {obj});
        g.st32(0x6B41A4u, 0);
    }
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
