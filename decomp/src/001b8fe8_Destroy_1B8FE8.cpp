// 0x1B8FE8 Destroy_1B8FE8(obj, free): vtable 0x69CE68 at +0x258; the buffers at +0x2A8 and +0x2AC are freed and
// cleared; the list at +0x318 {count, head, tail} (vtable 0x69CD58 at +0x324; node: +4 next, +8 prev) frees each
// node from the head; then the base destructor 0x1AEEA0(obj, free).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B8FE8, Destroy_1B8FE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t freeIt = reg64(ctx, 5);
    g.st32(obj + 0x258u, 0x69CE68u);
    for (uint32_t off : {0x2A8u, 0x2ACu})
    {
        const uint32_t buf = g.ld32(obj + off);
        setReg(ctx, 4, buf);
        if (buf != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buf});
            g.st32(obj + off, 0);
        }
    }
    const uint32_t list = obj + 0x318u;
    setReg(ctx, 2, 0x69CD58u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x69CD58u);
    if (g.ld32(list + 4u) != 0)
    {
        uint32_t node = g.ld32(list + 4u);
        setReg(ctx, 4, node);
        while (node != 0)
        {
            if (g.ld32(node + 8u) == 0)
                g.st32(list + 4u, g.ld32(node + 4u));
            else
                g.st32(g.ld32(node + 8u) + 4u, g.ld32(node + 4u));
            if (g.ld32(node + 4u) == 0)
                g.st32(list + 8u, g.ld32(node + 8u));
            else
                g.st32(g.ld32(node + 4u) + 8u, g.ld32(node + 8u));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1u);
            node = g.ld32(list + 4u);
            setReg(ctx, 2, node);
            setReg(ctx, 4, node);
        }
    }
    setReg64(ctx, 5, freeIt);
    call(rdram, ctx, runtime, 0x1AEEA0u, {obj});
    retVoid(ctx);
}
