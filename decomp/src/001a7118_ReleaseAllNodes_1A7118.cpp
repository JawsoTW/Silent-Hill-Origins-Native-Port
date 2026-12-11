// 0x1A7118 ReleaseAllNodes_1A7118(list): hands every node of the list (+0x10, linked by +8) back to the pool at
// +8 (PushFront_1A54A0), first taking the list's +0x1C off the use count of each node's handle entry (not below 0);
// then clears +0xC, +0x14 and +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7118, ReleaseAllNodes_1A7118, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // the node's handle entry, or 0 when the table is missing or the handle out of range
    auto entryOf = [&](uint32_t handle) -> uint32_t {
        const uint32_t table = g.ld32(0x6F81B8u);
        if (table == 0 || handle >= g.ld32(0x6F81B4u))
            return 0;
        return table + handle * 0x30;
    };
    const uint32_t list = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(list + 0x10) == 0)
        setReg(ctx, 2, 0x700000u); // v0 as the game leaves it: the table's upper half
    for (uint32_t node = g.ld32(list + 0x10); node != 0;)
    {
        const uint32_t entry = entryOf(g.ld16(node + 0x20));
        if (entry != 0)
        {
            const uint32_t word = g.ld16(entry + 0x2E), uses = word & 0x7FFF, amount = g.ld16(list + 0x1C);
            const uint32_t left = uses < amount ? 0u : (uses - amount) & 0xFFFF;
            g.st16(entry + 0x2E, (left & 0x7FFF) | (word & 0x8000));
        }
        const uint32_t next = g.ld32(node + 8);
        call(rdram, ctx, runtime, 0x1A54A0u, {g.ld32(list + 8), node});
        node = next;
    }
    g.st32(list + 0xC, 0);
    g.st32(list + 0x14, 0);
    g.st32(list + 0x10, 0);
    retVoid(ctx);
}
