// 0x206F38 FindFirstMatch(node, out): r = 0x2506B0(node, out); when r is not 0 it is stored in *out and 0 is
// returned (stop); otherwise the search goes on below node with 0x2266F0(node, FindFirstMatch, out) and node is
// returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206F38, FindFirstMatch, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t node = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t found = call(rdram, ctx, runtime, 0x2506B0u);
    setReg(ctx, 5, 0x200000u);
    if (found != 0)
    {
        st32(rdram, out, found);
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2266F0u, {node, 0x206F38u, out});
    ret(ctx, node);
}
