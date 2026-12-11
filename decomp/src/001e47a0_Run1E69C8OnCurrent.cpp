// 0x1E47A0 Run1E69C8OnCurrent(x): 0x1E69C8(obj, x) for the object at (word at 0x33E720) when there is one and the
// word at 0x33E700 is not 0. v0 is left as 0x340000 otherwise, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E47A0, Run1E69C8OnCurrent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 5, reg64(ctx, 4));
    const uint32_t obj = g.ld32(0x33E720u);
    setReg(ctx, 4, obj);
    if (obj == 0 || g.ld32(0x33E700u) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1E69C8u);
    retVoid(ctx);
}
