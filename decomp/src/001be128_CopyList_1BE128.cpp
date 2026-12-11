// 0x1BE128 CopyList_1BE128(obj, src): appends a node for each item of the list at (src+0x40)+4 (+0 item, +4 next) to
// the list at obj+0x2E0 {count, head, tail}, then obj+0x2DC = obj + 0x2E0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE128, CopyList_1BE128, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t list = obj + 0x2E0u;
    for (uint32_t s = g.ld32(g.ld32(arg(ctx, 1) + 0x40u) + 4u); s != 0; s = g.ld32(s + 4u))
    {
        const uint32_t item = g.ld32(s);
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        g.st32(node, item);
        const uint32_t oldTail = g.ld32(list + 8u);
        g.st32(node + 4u, 0);
        g.st32(node + 8u, oldTail);
        if (const uint32_t tail = g.ld32(list + 8u))
            g.st32(tail + 4u, node);
        if (g.ld32(list + 4u) == 0)
            g.st32(list + 4u, node);
        g.st32(list + 8u, node);
        g.st32(list, g.ld32(list) + 1u);
        setReg(ctx, 3, node);
    }
    g.st32(obj + 0x2DCu, list);
    ret(ctx, list);
}
