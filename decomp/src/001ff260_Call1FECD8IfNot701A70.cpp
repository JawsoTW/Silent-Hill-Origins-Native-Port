// 0x1FF260 Call1FECD8IfNot701A70(a, p, c, d): 0x1FECD8(a, p, c, d & 0xFFFF) unless *p is the word at 0x701A70
// (then returns *p).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF260, Call1FECD8IfNot701A70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 7, reg64(ctx, 7) & 0xFFFFu);
    const uint32_t v = g.ld32(arg(ctx, 1));
    setReg(ctx, 2, v);
    if (v != g.ld32(0x701A70u))
        call(rdram, ctx, runtime, 0x1FECD8u);
    retVoid(ctx);
}
