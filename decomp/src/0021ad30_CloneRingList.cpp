// 0x21AD30 CloneRingList(list): copies a list {+0, +4 first node, +8 count, +0x14} into a new header (0x21B2D8(list))
// with new nodes (0x21B348) holding each node's first 16 bytes (the first 8 copied unaligned, ldl/sdl), linked in a
// ring through +0x10 (the last node points back at the first). Returns the copy, or 0 when an allocation fails (the
// copy made so far stays).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AD30, CloneRingList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint32_t copy = call(rdram, ctx, runtime, 0x21B2D8u, {});
    if (copy == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(copy + 0x8u, g.ld32(list + 0x8u));
    g.st32(copy + 0x0u, g.ld32(list + 0x0u));
    g.st32(copy + 0x14u, g.ld32(list + 0x14u));
    uint32_t from = g.ld32(list + 0x4u), last = 0;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(list + 0x8u)); ++i, from = g.ld32(from + 0x10u))
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x21B348u, {});
        if (node == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint64_t head = g.ldu64(from);
        const uint32_t third = g.ld32(from + 0x8u); // both read before the stores, +0xC after them (as the game)
        g.stu64(node, head);
        g.st32(node + 0x8u, third);
        setReg(ctx, 4, third); // the copy goes through a0, where the next allocation still sees it
        g.st32(node + 0xCu, g.ld32(from + 0xCu));
        if (last == 0)
        {
            g.st32(copy + 0x4u, node);
            g.st32(node + 0x10u, node);
        }
        else
        {
            g.st32(node + 0x10u, g.ld32(last + 0x10u));
            g.st32(last + 0x10u, node);
        }
        last = node;
    }
    ret(ctx, copy);
}
