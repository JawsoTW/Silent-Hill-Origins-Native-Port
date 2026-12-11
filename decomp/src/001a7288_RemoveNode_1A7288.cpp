// 0x1A7288 RemoveNode_1A7288(list, node): when the node has a handle, takes the list's +0x1C off the use count
// of its entry (not below 0, the flag kept; a missing entry is not checked, so the halfword at 0x2E is used), then
// ListUnlink_1A9E38(list, node).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7288, RemoveNode_1A7288, ps2x_decomp::Calls)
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
    const Frame frame(ctx, 0x10);
    const uint32_t handle = g.ld16(node + 0x20);
    if (handle != 0xFFFF)
    {
        const uint32_t entry = entryOf(handle), word = g.ld16(entry + 0x2E), uses = word & 0x7FFF;
        const uint32_t amount = g.ld16(list + 0x1C);
        const uint32_t left = uses < amount ? 0u : (uses - amount) & 0xFFFF;
        g.st16(entry + 0x2E, (left & 0x7FFF) | (word & 0x8000));
    }
    call(rdram, ctx, runtime, 0x1A9E38u, {list, node});
    retVoid(ctx);
}
