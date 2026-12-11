// 0x1B2548 AddUnique_1B2548(obj, item): 1 when item was appended to the list at obj+8 {count, head, tail; nodes {item,
// next, prev}}; 0 for no item or when an item with its id (+0x4C) is already there (0x1B25F0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2548, AddUnique_1B2548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1B25F0u, {obj, g.ld32(item + 0x4Cu)});
    if (item64 == 0 || reg64(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t list = obj + 8u;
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
    g.st32(obj + 8u, g.ld32(obj + 8u) + 1u);
    setReg(ctx, 3, node);
    ret(ctx, 1);
}
