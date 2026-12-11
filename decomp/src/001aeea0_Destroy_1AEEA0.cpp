// 0x1AEEA0 Destroy_1AEEA0(obj, free): vtable 0x69BAD8 at +0x258; the buffer at +0x48 is freed and cleared; the list
// at +0x30 {count, head, tail} (vtable 0x69BBE8 at +0x3C; node: +4 next, +8 prev) frees each node from the head;
// with bit 0 of free, obj is freed (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AEEA0, Destroy_1AEEA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t freeIt = reg64(ctx, 5);
    g.st32(obj + 0x258u, 0x69BAD8u);
    const uint32_t buf = g.ld32(obj + 0x48u);
    setReg(ctx, 4, buf);
    if (buf != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {buf});
        g.st32(obj + 0x48u, 0);
    }
    const uint32_t list = obj + 0x30u;
    setReg(ctx, 2, 0x69BBE8u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x69BBE8u);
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
    if (freeIt & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
