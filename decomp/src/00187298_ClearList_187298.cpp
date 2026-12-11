// 0x187298 ClearList_187298(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable} that does not own its nodes: sets the vtable to 0x698738, then takes each node off the front (node +0
// next,
// +4 previous) and counts it off; when flags bit 0 is set the list itself is freed (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187298, ClearList_187298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698738u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
        const uint32_t next = g.ld32(node), prev = g.ld32(node + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev, next);
        if (next == 0)
            g.st32(list + 8, prev);
        else
            g.st32(next + 4, prev);
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
