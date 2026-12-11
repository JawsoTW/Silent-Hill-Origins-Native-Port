// 0x205D98 Call313F10_6A3EA8(a, b): 0x313F10(b, 0x6A3EA8, word at 0x5C028C, a).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205D98, Call313F10_6A3EA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 7, reg64(ctx, 4));
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 6, g.ld32(0x5C028Cu));
    setReg(ctx, 5, 0x6A3EA8u);
    call(rdram, ctx, runtime, 0x313F10u);
    retVoid(ctx);
}
