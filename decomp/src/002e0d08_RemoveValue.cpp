// 0x2E0D08 RemoveValue (list, value): looks backwards from list->prev for the node holding value (+8; the head's own +8 is checked too
// once the walk gets back to it); unlinks it, gives it back to the pool 0x7080E0 (0x2E07A8, a2 = its next, a3 = it) and
// returns list; 0 when not found
#include "decomp_d.h"

PS2X_DECOMP(0x2E0D08, RemoveValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t list64 = reg64(ctx, 4), value = reg64(ctx, 5);
    uint32_t node = g.ld32(list + 4);
    while (sext(g.ld32(node + 8)) != value)
    {
        if (sext(node) == list64)
        {
            ret(ctx, 0);
            return;
        }
        node = g.ld32(node + 4);
    }
    const uint32_t prev = g.ld32(node + 4);
    const uint32_t next = g.ld32(node);
    g.st32(next + 4, prev);
    const uint32_t prevAgain = g.ld32(node + 4);
    g.st32(prevAgain, g.ld32(node));
    jal(rdram, ctx, runtime, 0x2E07A8u, {0x7080E0u, node, next, node});
    setReg64(ctx, 2, list64);
    retVoid(ctx);
}
