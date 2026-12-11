// 0x13B1F0 CallUnlessCurrent_13B1F0(a0, item): unless item->+0 is the word at 0x6B45F8, func_1291D0
// (0x1291D0)(a0, item) and returns what that returns; else returns item->+0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B1F0, CallUnlessCurrent_13B1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t current = g.ld32(0x6B45F8u);
    const uint32_t first = g.ld32(arg(ctx, 1));
    setReg(ctx, 3, current);
    setReg(ctx, 2, first);
    if (first != current)
        call(rdram, ctx, runtime, 0x1291D0u);
    retVoid(ctx);
}
