// 0x23B490 CreateTwoContextRasters(): clears 0x6B3F30, then creates two 0x0 rasters of type 0x80 (0x2286C0
// RwRasterCreate(0, 0, 0, 0x80)): the first kept at gp-0x7138, the second at 0x6B3F3C. Returns 1 when both worked
// (clearing gp-0x7130); when only the first did, destroys it (0x228388, the gp-0x7138 one) and clears 0x6B3F38;
// returns 0 then and when the first failed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23B490, CreateTwoContextRasters, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F30u, 0);
    const uint32_t first = call(rdram, ctx, runtime, 0x2286C0u, {0, 0, 0, 0x80});
    g.st32(reg(ctx, 28) - 0x7138u, first);
    if (first == 0)
        return ret(ctx, 0);
    const uint32_t second = call(rdram, ctx, runtime, 0x2286C0u, {0, 0, 0, 0x80});
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F3Cu, second);
    if (second != 0)
    {
        g.st32(reg(ctx, 28) - 0x7130u, 0);
        return ret(ctx, 1);
    }
    call(rdram, ctx, runtime, 0x228388u, {g.ld32(reg(ctx, 28) - 0x7138u)});
    setReg(ctx, 1, 0x6B0000u);
    g.st32(0x6B3F38u, 0);
    ret(ctx, 0);
}
