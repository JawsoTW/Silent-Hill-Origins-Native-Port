// 0x289A20 DispatchByType289A20(object): calls the type's handler (+0, jump table 0x6ACE20 in the game, read from the
// ELF): type 1 -> 0x28A320, 2 -> 0x28C678, 3 -> 0x289BF8, 4 -> 0x2907F8, each called with the object; types 0..4
// return the object (type 0 without a call), 5 and up return 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289A20, DispatchByType289A20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t type = g.ld32(object);
    if (type >= 5u)
        return ret(ctx, 0);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, 0x6ACE20u + type * 4u);
    uint32_t handler = 0;
    switch (type)
    {
    case 1: handler = 0x28A320u; break;
    case 2: handler = 0x28C678u; break;
    case 3: handler = 0x289BF8u; break;
    case 4: handler = 0x2907F8u; break;
    default: break; // type 0
    }
    if (handler != 0)
    {
        call(rdram, ctx, runtime, handler, {object});
    }
    return ret(ctx, object);
}
