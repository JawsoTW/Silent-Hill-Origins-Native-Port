// 0x1A9010 DeletingDtor_69B490_1A9010(obj, flags): sets obj +0x50 (a vtable) to 0x69B490, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable. (funcs2 starts it 2 words early, a dead tail; the same code as 0x1A6EA0.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9010, DeletingDtor_69B490_1A9010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B490u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj + 0x50u, 0x69B490u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
