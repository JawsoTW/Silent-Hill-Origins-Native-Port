// 0x1A8A08 DeletingDtor_69B440_1A8A08(obj, flags): sets obj +0 (a vtable) to 0x69B440, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8A08, DeletingDtor_69B440_1A8A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B440u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj, 0x69B440u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
