// 0x10F2A8 CallOnMain_10F2A8(x, y): func_10E570 (0x10E570)(the object at 0x3382F0, y, x); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F2A8, CallOnMain_10F2A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(0x3382F0u));
    call(rdram, ctx, runtime, 0x10E570u);
    retVoid(ctx);
}
