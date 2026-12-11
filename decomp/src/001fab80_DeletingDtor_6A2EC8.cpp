// 0x1FAB80 DeletingDtor_6A2EC8(obj, flags): obj's vtable (+4) = 0x6A2EC8, then frees obj (0x2022E0) when bit 0 of
// flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAB80, DeletingDtor_6A2EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 4u, 0x6A2EC8u);
    setReg(ctx, 2, 0x6A2EC8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
