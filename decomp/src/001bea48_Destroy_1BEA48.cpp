// 0x1BEA48 Destroy_1BEA48(obj, flags): base destructor 0x1BD758(obj); the list at obj+0x1C {count, head, tail, vtable
// 0x69D7E0 at +0xC; nodes +0 next, +4 prev} is unlinked node by node; obj is freed (0x2022E0) for flags bit 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BEA48, Destroy_1BEA48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1BD758u, {obj, flags});
    const uint32_t list = obj + 0x1Cu;
    setReg(ctx, 5, list);
    g.st32(list + 0xCu, 0x69D7E0u);
    while (const uint32_t node = g.ld32(list + 4u))
    {
        const uint32_t prev = g.ld32(node + 4u), next = g.ld32(node);
        if (prev != 0)
            g.st32(prev, next);
        else
            g.st32(list + 4u, next);
        const uint32_t next2 = g.ld32(node), prev2 = g.ld32(node + 4u);
        if (next2 != 0)
            g.st32(next2 + 4u, prev2);
        else
            g.st32(list + 8u, prev2);
        g.st32(list, g.ld32(list) - 1u);
        setReg(ctx, 3, node);
        setReg(ctx, 4, next2);
    }
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
