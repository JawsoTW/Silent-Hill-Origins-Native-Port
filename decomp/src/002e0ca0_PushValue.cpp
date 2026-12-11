// 0x2E0CA0 PushValue (list, value): n = 0x2E0600(0x7080E0, 0x30804) (a node from the pool); when it worked, n->value (+8) = value and
// n goes first in the list (n->next = the old first, n->prev = list); returns n
#include "decomp_d.h"

PS2X_DECOMP(0x2E0CA0, PushValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t node = jal(rdram, ctx, runtime, 0x2E0600u, {0x7080E0u, 0x30804u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(node + 8, value);
    const uint32_t first = g.ld32(list);
    g.st32(node + 4, list);
    g.st32(node, first);
    g.st32(g.ld32(list) + 4, node);
    g.st32(list, node);
    retVoid(ctx);
}
