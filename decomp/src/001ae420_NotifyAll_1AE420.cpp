// 0x1AE420 NotifyAll_1AE420(x): 0x1D1AC8(x), then 0x1ACE58(node, x) for each node of the list at *0x6F8618 (+4 next).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE420, NotifyAll_1AE420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1D1AC8u, {x});
    setReg(ctx, 2, 0x700000u);
    for (uint32_t node = g.ld32(0x6F8618u); node != 0; node = g.ld32(node + 4u))
        call(rdram, ctx, runtime, 0x1ACE58u, {node, x});
    retVoid(ctx);
}
