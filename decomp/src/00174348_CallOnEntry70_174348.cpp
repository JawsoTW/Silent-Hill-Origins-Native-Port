// 0x174348 CallOnEntry70_174348(table, i): entry i of the 0x18-byte entries of table: func_255658
// (0x255658)(entry->+0x70) when that is set, returning what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174348, CallOnEntry70_174348, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = arg(ctx, 1) * 0x18u + arg(ctx, 0);
    setReg(ctx, 3, arg(ctx, 1) * 0x18u);
    const uint32_t target = g.ld32(entry + 0x70);
    setReg(ctx, 4, target);
    setReg64(ctx, 2, 0);
    if (target != 0)
        call(rdram, ctx, runtime, 0x255658u);
    retVoid(ctx);
}
