// 0x305060 ReleaseNode (tree, node, owner): drops one reference of the node's entry (0x304EA0(node->+0x1C->+8, owner), +8); when it reaches 0 the
// entry is freed (0x304FA0(table, entry)) and every child (node->+4 of them, indexes at node->+8, -1 = none) that is not in use (by
// the 0x305020(node->+0 + 0x20, owner) index into the child's 12-byte record at node->+0->+0x30: its +4 table, or its
// +8 when the index is -1) is released too (recursively, the child node = tree->+8 + index * 0x28); returns 0, or the
// count left
#include "decomp_d.h"

PS2X_DECOMP(0x305060, ReleaseNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t tree = arg(ctx, 0), node = arg(ctx, 1), owner = arg(ctx, 2);
    const uint32_t key = g.ld32(node) + 0x20;
    const uint32_t entry = jal(rdram, ctx, runtime, 0x304EA0u, {g.ld32(g.ld32(node + 0x1C) + 8), owner});
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t left = g.ld32(entry + 8) - 1;
    g.st32(entry + 8, left);
    if (left != 0)
    {
        ret(ctx, left);
        return;
    }
    jal(rdram, ctx, runtime, 0x304FA0u, {g.ld32(g.ld32(node + 0x1C) + 8), entry});
    for (uint32_t k = 0; k < g.ld32(node + 4); ++k)
    {
        if (g.ld32(g.ld32(node + 8) + k * 4) == 0xFFFFFFFFu)
            continue;
        const uint32_t record = g.ld32(g.ld32(node) + 0x30) + k * 0xC;
        jal(rdram, ctx, runtime, 0x305020u, {key, owner});
        const uint64_t index = reg64(ctx, 2);
        const uint32_t inUse = index != ~0ull ? g.ld32(g.ld32(record + 4) + (static_cast<uint32_t>(index) << 2))
                                              : g.ld32(record + 8);
        if (inUse == 0)
        {
            const uint32_t child = g.ld32(tree + 8) + g.ld32(g.ld32(node + 8) + k * 4) * 0x28;
            jal(rdram, ctx, runtime, 0x305060u, {tree, child, owner});
        }
    }
    ret(ctx, 0);
}
