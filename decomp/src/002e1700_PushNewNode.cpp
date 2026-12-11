// 0x2E1700 PushNewNode (obj): n = 0x2E15D0(obj->+4); when it worked, puts n first in the ring at obj + 0xC (n->next = the old
// first, n->prev = obj + 0xC) and returns n; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E1700, PushNewNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t node = jal(rdram, ctx, runtime, 0x2E15D0u, {g.ld32(obj + 4)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = g.ld32(obj + 0xC);
    g.st32(node + 4, obj + 0xC);
    g.st32(node, first);
    g.st32(g.ld32(obj + 0xC) + 4, node);
    g.st32(obj + 0xC, node);
    ret(ctx, node);
}
