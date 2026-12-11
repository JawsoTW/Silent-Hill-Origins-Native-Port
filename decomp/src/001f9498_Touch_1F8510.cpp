// 0x1F9498 Touch_1F8510(): p = *0x1F8510(); p+0x14 = 1 and the 64-bit count at p+0x20 goes up by 1; returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9498, Touch_1F8510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1F8510u);
    const uint32_t p = g.ld32(reg(ctx, 2));
    const uint64_t count = g.ld64(p + 0x20u);
    g.st32(p + 0x14u, 1);
    g.st64(p + 0x20u, count + 1u);
    setReg(ctx, 2, p);
    retVoid(ctx);
}
