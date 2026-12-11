// 0x10F1F0 CallOnMain3_10F1F0(x, y, z): func_10C500 (0x10C500)(the object at 0x3382F0, y, x, z); returns what
// that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F1F0, CallOnMain3_10F1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 4, g.ld32(0x3382F0u));
    setReg64(ctx, 6, x);
    call(rdram, ctx, runtime, 0x10C500u);
    retVoid(ctx);
}
