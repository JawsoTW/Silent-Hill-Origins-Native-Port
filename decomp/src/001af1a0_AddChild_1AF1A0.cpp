// 0x1AF1A0 AddChild_1AF1A0(obj, item): appends a new node {item, next 0, prev} to the list at obj+0x30 {count, head,
// tail} and sets item+0x40 = obj (nothing for no item).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF1A0, AddChild_1AF1A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = obj + 0x30u;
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
    const uint32_t n = g.ld32(obj + 0x30u) + 1u;
    g.st32(obj + 0x30u, n);
    g.st32(item + 0x40u, obj);
    setReg(ctx, 3, node);
    ret(ctx, n);
}
