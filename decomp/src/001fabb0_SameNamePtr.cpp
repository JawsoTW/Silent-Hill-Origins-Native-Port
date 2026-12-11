// 0x1FABB0 SameNamePtr(a, b): 1 if a == b (whole registers) or strcmp(*a, *b) == 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FABB0, SameNamePtr, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == reg64(ctx, 4))
        return ret(ctx, 1);
    const uint32_t sa = g.ld32(arg(ctx, 0));
    const uint32_t sb = g.ld32(arg(ctx, 1));
    call(rdram, ctx, runtime, 0x31287Cu, {sa, sb});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 1u);
}
