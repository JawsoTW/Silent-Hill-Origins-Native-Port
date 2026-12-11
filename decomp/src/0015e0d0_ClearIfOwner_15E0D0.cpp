// 0x15E0D0 ClearIfOwner_15E0D0(owner, slot): when slot+0x44 is owner, clears slot+0x48, +0x50, +0x4C and +0x44.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E0D0, ClearIfOwner_15E0D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), slot = arg(ctx, 1);
    setReg(ctx, 2, g.ld32(slot + 0x44u));
    if (reg64(ctx, 2) == reg64(ctx, 4))
    {
        g.st32(slot + 0x48u, 0u);
        g.st32(slot + 0x50u, 0u);
        g.st32(slot + 0x4Cu, 0u);
        g.st32(slot + 0x44u, 0u);
    }
    (void)owner;
    retVoid(ctx);
}
