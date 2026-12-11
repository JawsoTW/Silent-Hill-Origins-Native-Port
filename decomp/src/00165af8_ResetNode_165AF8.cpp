// 0x165AF8 ResetNode_165AF8(tree, node): like BuildNode_165BC0, for nodes that have a first word: a node whose current
// kind (node->+0x24 table, entry node->+0x28 (byte), its byte +4) is 3 is handled by func_164248 (0x164248)(tree,
// node); any other node without data +0x3C gets a new 0x40 block (func_2023C0 (0x2023C0)(0x40, 2)) filled by
// func_1643D8 (0x1643D8)(tree, node, block) and stored there. Then +0x40..+0x50, +0x58 and +0x5C are cleared and it
// goes on with the next node node->+0x60 (recursively). A node whose first word is 0 is left alone.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165AF8, ResetNode_165AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t tree = reg64(ctx, 4), nodeWhole = reg64(ctx, 5);
    const uint32_t node = static_cast<uint32_t>(nodeWhole);
    const Frame frame(ctx, 0x40);
    if (g.ld32(node) == 0)
        return ret(ctx, 0u);
    setReg(ctx, 5, 3);
    const uint32_t kind = g.ld8(g.ld32(node + 0x24) + (static_cast<uint32_t>(g.ld8(node + 0x28)) << 2) + 4);
    if (kind == 3)
    {
        setReg64(ctx, 4, tree);
        setReg64(ctx, 5, nodeWhole);
        call(rdram, ctx, runtime, 0x164248u);
    }
    else if (const uint32_t data = g.ld32(node + 0x3C); data != 0)
    {
        setReg(ctx, 2, data);
    }
    else
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
        const uint64_t block = reg64(ctx, 2);
        setReg64(ctx, 4, tree);
        setReg64(ctx, 5, nodeWhole);
        setReg64(ctx, 6, block);
        call(rdram, ctx, runtime, 0x1643D8u);
        g.st32(node + 0x3C, static_cast<uint32_t>(block));
    }
    const uint32_t next = g.ld32(node + 0x60);
    setReg(ctx, 5, next);
    for (const uint32_t field : {0x48u, 0x4Cu, 0x40u, 0x44u, 0x50u, 0x5Cu, 0x58u})
        g.st32(node + field, 0);
    if (next != 0)
    {
        setReg64(ctx, 4, tree);
        call(rdram, ctx, runtime, 0x165AF8u);
    }
    retVoid(ctx);
}
