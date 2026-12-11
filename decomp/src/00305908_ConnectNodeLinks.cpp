// 0x305908 ConnectNodeLinks (root, world): for each of root's nodes (+4 of them, 0x28 bytes each from +8): every entry (0x24 bytes) of the node's
// list (+0x1C -> +8: count +0, entries +0xC) without an object (+0xC) gets a new one (0x3051B0(world); none: error 0x20
// reported (0x24A120 / 0x24A068) and 0x20 returned) attached by 0x305208(object, entry); then for each link (+4 of them,
// node indices at +8, -1 for none) the linked node's entries that are in use (+4) are matched in this node's list
// (0x304EA0(list, entry +0)); a match whose mask (+0x18) has the link's bit shares its object: given to the entry
// (0x305208, +0xC) or joined with the entry's own (0x305218(world, entry +0xC, match +0xC)); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x305908, ConnectNodeLinks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t root = arg(ctx, 0), world = arg(ctx, 1);
    g.st32(frame.at(0x10), root);
    uint32_t left = g.ld32(root + 4), node = g.ld32(root + 8);
    auto listOf = [&](uint32_t n) { return g.ld32(g.ld32(n + 0x1C) + 8); };
    do
    {
        for (uint32_t i = 0, off = 0; i < g.ld32(listOf(node)); ++i, off += 0x24)
        {
            const uint32_t entry = g.ld32(listOf(node) + 0xC) + off;
            if (g.ld32(entry + 0xC) != 0)
                continue;
            const uint32_t made = jal(rdram, ctx, runtime, 0x3051B0u, {world});
            g.st32(entry + 0xC, made);
            if (reg64(ctx, 2) == 0)
            {
                g.st32(frame.at(0), 1);
                g.st32(frame.at(4), jal(rdram, ctx, runtime, 0x24A120u, {0x20}));
                jal(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
                ret(ctx, 0x20);
                return;
            }
            jal(rdram, ctx, runtime, 0x305208u, {made, entry});
        }
        --left;
        g.st32(frame.at(0x14), left);
        g.st32(frame.at(0x1C), node + 0x28);
        for (uint32_t link = 0; link < g.ld32(node + 4); link = g.ld32(frame.at(0x18)))
        {
            g.st32(frame.at(0x18), link + 1);
            const uint32_t index = g.ld32(g.ld32(node + 8) + link * 4);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t other = g.ld32(g.ld32(frame.at(0x10)) + 8) + index * 0x28;
            const uint32_t bit = 1u << (link & 31);
            for (uint32_t j = 0, off = 0; j < g.ld32(listOf(other)); ++j, off += 0x24)
            {
                const uint32_t entry = g.ld32(listOf(other) + 0xC) + off;
                if (g.ld32(entry + 4) == 0)
                    continue;
                const uint32_t match = jal(rdram, ctx, runtime, 0x304EA0u, {listOf(node), g.ld32(entry)});
                if (reg64(ctx, 2) == 0 || (g.ld32(match + 0x18) & bit) == 0)
                    continue;
                if (g.ld32(entry + 0xC) == 0)
                {
                    jal(rdram, ctx, runtime, 0x305208u, {g.ld32(match + 0xC), entry});
                    g.st32(entry + 0xC, g.ld32(match + 0xC));
                }
                else
                    jal(rdram, ctx, runtime, 0x305218u, {world, g.ld32(entry + 0xC), g.ld32(match + 0xC)});
            }
        }
        left = g.ld32(frame.at(0x14));
        node = g.ld32(frame.at(0x1C));
    } while (left != 0);
    ret(ctx, 0);
}
