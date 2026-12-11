// 0x2A9DE8 SetTreeFloat50 (node, f12): for a group node (node->+0x5C points at 8): itself on each of its children (node->+0x40:
// {array +0, count +4}, 0x60 bytes each, the count read again each time); then node->+0x50 = f12. Returns what the
// game's v0 holds: the node's +0x5C when it isn't a group, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2A9DE8, SetTreeFloat50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const float v = ctx->f[12];
    const uint32_t type = g.ld32(node + 0x5C);
    uint32_t r = type;
    if (g.ld16(type) == 8)
    {
        r = 0;
        for (uint32_t i = 0, off = 0; i < g.ld32(g.ld32(node + 0x40) + 4); ++i, off += 0x60)
        {
            ctx->f[12] = v;
            jal(rdram, ctx, runtime, 0x2A9DE8u, {g.ld32(g.ld32(node + 0x40)) + off});
        }
    }
    g.stf(node + 0x50, v);
    ret(ctx, r);
}
