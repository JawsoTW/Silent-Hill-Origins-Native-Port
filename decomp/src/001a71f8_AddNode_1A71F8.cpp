// 0x1A71F8 AddNode_1A71F8(list, node): PushFrontList_1A9E00(list, node), then, when the node has a handle,
// adds the list's +0x1C to the use count of its entry (15 bits, the flag kept). A missing entry is not checked: the
// game
// then updates the halfword at address 0x2E.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A71F8, AddNode_1A71F8, ps2x_decomp::Calls)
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
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x1A9E00u, {list, node});
    const uint32_t handle = g.ld16(node + 0x20);
    if (handle != 0xFFFF)
    {
        const uint32_t entry = entryOf(handle), word = g.ld16(entry + 0x2E);
        g.st16(entry + 0x2E, ((word & 0x7FFF) + g.ld16(list + 0x1C) & 0x7FFF) | (word & 0x8000));
        setReg(ctx, 2, word & 0x8000); // v0 as the game leaves it: the flag
    }
    else
        setReg(ctx, 2, 0x700000u); // (the table's upper half)
    retVoid(ctx);
}
