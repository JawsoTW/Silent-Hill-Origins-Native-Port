// 0x21C008 NewClear80_21C008(obj): r = obj's allocator method ((obj+4)+0) called with (obj, 0, 0x84); r+0x80 = 0;
// returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C008, NewClear80_21C008, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(g.ld32(arg(ctx, 0) + 4u));
    setReg(ctx, 2, fn);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x84u);
    call(rdram, ctx, runtime, fn);
    g.st32(reg(ctx, 2) + 0x80u, 0);
    retVoid(ctx);
}
