// 0x2E3C58 CreateNode2E3C58 (owner, flags, node, ext4, ext8, tag): sets up a node (type +0xC: 0 for a given one, else 2 for one from the pool
// 0x708310 through 0x2E0600(.., 0x30809); 0 when that fails), +0x58 = tag. Owner 0 means the default at gp-0x6F98 (none
// while gp-0x73B8 is set). flags bit 2: a 0x18-byte extension at +0x4C (ext4, marked +0xC bit 4, or one from pool 0x708338),
// cleared (0x3124F4 = memset) and marked bit 2; bit 3 the same with 8 bytes at +0x50 (ext8 / bit 5, pool 0x708360, bit 3).
// A failed extension frees the node (0x2E4360) and returns 0. Then 0x2E36C0(node), puts it on the owner's ring (+0x10
// head, node +0x18) and returns it
#include "decomp_d.h"

PS2X_DECOMP(0x2E3C58, CreateNode2E3C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t owner = arg(ctx, 0), node = arg(ctx, 2);
    const uint32_t flags = arg(ctx, 1), ext4 = arg(ctx, 3), ext8 = arg(ctx, 4), tag = arg(ctx, 5);
    const uint32_t gp = reg(ctx, 28);
    if (owner == 0)
        owner = g.ld32(gp - 0x73B8) != 0 ? 0 : g.ld32(gp - 0x6F98);
    if (node != 0)
        g.st32(node + 0xC, 0);
    else
    {
        node = jal(rdram, ctx, runtime, 0x2E0600u, {0x708310u, 0x30809u});
        if (node == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(node + 0xC, 2);
    }
    g.st32(node + 0x58, tag);
    // the two optional extensions: (flag, given one, pool, slot, own-mark, bytes, done-mark)
    struct Ext { uint32_t flag, given, pool, slot, own, bytes, done; };
    const Ext exts[2] = {{4, ext4, 0x708338u, 0x4C, 0x10, 0x18, 4}, {8, ext8, 0x708360u, 0x50, 0x20, 8, 8}};
    for (const Ext &e : exts)
    {
        if ((flags & e.flag) == 0)
            continue;
        if (e.given != 0)
        {
            g.st32(node + e.slot, e.given);
            g.st32(node + 0xC, g.ld32(node + 0xC) | e.own);
        }
        else
        {
            const uint32_t ext = jal(rdram, ctx, runtime, 0x2E0600u, {e.pool, 0x30809u});
            g.st32(node + e.slot, ext);
            if (ext == 0)
            {
                jal(rdram, ctx, runtime, 0x2E4360u, {node});
                ret(ctx, 0);
                return;
            }
        }
        jal(rdram, ctx, runtime, 0x3124F4u, {g.ld32(node + e.slot), 0, e.bytes});
        g.st32(node + 0xC, g.ld32(node + 0xC) | e.done);
    }
    jal(rdram, ctx, runtime, 0x2E36C0u, {node});
    if (owner != 0)
    {
        const uint32_t ring = owner + 0x10, link = node + 0x18;
        const uint32_t first = g.ld32(ring);
        g.st32(node + 0x1C, ring);
        g.st32(node + 0x18, first);
        g.st32(g.ld32(ring) + 4, link);
        g.st32(ring, link);
    }
    ret(ctx, node);
}
