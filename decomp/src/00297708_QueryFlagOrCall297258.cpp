// 0x297708 QueryFlagOrCall297258(obj, what): for what 1, bit 8 of the word at obj; anything else goes to
// 0x297258(obj, what) and returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297708, QueryFlagOrCall297258, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 5) == 1)
        return ret(ctx, (g.ld32(arg(ctx, 0)) >> 8) & 1u);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x297258u);
    return ret(ctx, 0);
}
