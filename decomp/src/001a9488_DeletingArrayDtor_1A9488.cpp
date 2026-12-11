// 0x1A9488 DeletingArrayDtor_1A9488(obj, flags): (the elements need no clean-up) frees obj (0x2022E0) when bit 0 of
// flags is set; flags itself is passed on unchanged.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9488, DeletingArrayDtor_1A9488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
