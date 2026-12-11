// 0x204C98 FindAndClear8_203F88(a): e = 0x203F88(a, 0); when e is not 0, e+8 = 0. Returns e.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204C98, FindAndClear8_203F88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x203F88u);
    const uint32_t e = reg(ctx, 2);
    if (reg64(ctx, 2) != 0)
        g.st32(e + 8u, 0);
    retVoid(ctx);
}
