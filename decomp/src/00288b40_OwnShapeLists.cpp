// 0x288B40 OwnShapeLists (node): for node and each node after it (+0x14), unless it is null or its list already belongs to it (+4 = -1):
// the list of 0x18-byte entries (+0) is copied into a new block (0x24A160(0x18, 0x301A1) as a pool, 0x24A378 for the
// entries; when +4 is -1 the list and count come from 0x24A4A8 / 0x24A530), the old list freed through the hook at
// 0x7310D4 (only when there were entries), then +0 = the new block and +4 = -1. Returns node (0 when the block failed)
#include "decomp_d.h"

PS2X_DECOMP(0x288B40, OwnShapeLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t node = arg(ctx, 0);
    if (node == 0 || g.ld32(node + 4) == 0xFFFFFFFFu)
    {
        ret(ctx, node);
        return;
    }
    jal(rdram, ctx, runtime, 0x24A160u, {0x18, 0x301A1});
    const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t list;
    if (g.ld32(node + 4) != 0xFFFFFFFFu)
        list = g.ld32(node);
    else
    {
        jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(node)});
        list = static_cast<uint32_t>(reg64(ctx, 2));
    }
    const uint32_t stored = g.ld32(node + 4);
    uint32_t count = stored;
    if (count == 0xFFFFFFFFu)
    {
        jal(rdram, ctx, runtime, 0x24A530u, {g.ld32(node)});
        count = static_cast<uint32_t>(reg64(ctx, 2));
    }
    setReg(ctx, 5, stored); // left in a1 (and a2 = 0x30000) when there is nothing to copy
    setReg(ctx, 6, 0x30000);
    if (count != 0)
    {
        jal(rdram, ctx, runtime, 0x24A378u, {block, count, 0x301A1});
        const uint32_t entries = static_cast<uint32_t>(reg64(ctx, 2));
        setReg(ctx, 6, 0x18);
        if (entries != 0)
            jal(rdram, ctx, runtime, 0x1D7F70u, {entries, list, count * 0x18});
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {list});
    }
    g.st32(node, block);
    const uint32_t next = g.ld32(node + 0x14);
    g.st32(node + 4, 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x288B40u, {next});
    ret(ctx, node);
}
