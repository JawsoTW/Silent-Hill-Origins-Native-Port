// 0x178C30 CallHandler_178C30(a0, h): when h->+0x4 (a function) is set, calls it with (a0, h->+0x8) and
// returns what it returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178C30, CallHandler_178C30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 1);
    const uint32_t fn = g.ld32(h + 4);
    setReg(ctx, 2, fn);
    if (fn != 0)
    {
        setReg(ctx, 5, g.ld32(h + 8));
        call(rdram, ctx, runtime, fn);
    }
    retVoid(ctx);
}
