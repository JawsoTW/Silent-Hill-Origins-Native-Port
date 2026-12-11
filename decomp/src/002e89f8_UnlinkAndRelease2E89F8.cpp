// 0x2E89F8 UnlinkAndRelease2E89F8 (node): takes node out of its doubly linked list (+0x20 next, +0x24 prev: prev->next = next, next->prev = prev),
// calls 0x2DF5D8(node, prev) and then 0x2DC200(node)
#include "decomp_d.h"

PS2X_DECOMP(0x2E89F8, UnlinkAndRelease2E89F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const uint32_t prev = g.ld32(node + 0x24);
    g.st32(prev, g.ld32(node + 0x20));
    const uint32_t next = g.ld32(node + 0x20);
    g.st32(next + 4, g.ld32(node + 0x24));
    jal(rdram, ctx, runtime, 0x2DF5D8u, {node, prev});
    jal(rdram, ctx, runtime, 0x2DC200u, {node});
    retVoid(ctx);
}
