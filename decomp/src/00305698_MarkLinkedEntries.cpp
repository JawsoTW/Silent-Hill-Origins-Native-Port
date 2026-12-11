// 0x305698 MarkLinkedEntries (root): for each of root's nodes (+4 of them, at least one, 0x28 bytes each from +8): every used item (+4) of the
// node's definition (+0 -> +0x20: count, +0x24: items of 0xC bytes) gets an entry in the node's list (0x304EE0(list,
// item +0, 0, 1, node); none: error 0x20 reported (0x24A120 / 0x24A068) and 0x20 returned); then for each link (+4 of
// them, node indices at +8, -1 for none, descriptions of 0xC bytes at definition +0x30) every entry of the linked node's
// list is looked up in the definition (0x305020(items, entry +0): its slot picks a mode from description +4, -1 the
// default at +8); mode 2 skips it, mode 0 marks an existing entry (0x304EA0), others make one (0x304EE0, as above): the
// entry's mask (+0x18) gets the link's bit; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x305698, MarkLinkedEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t root = arg(ctx, 0);
    g.st32(frame.at(0x10), root);
    g.st32(frame.at(0x14), g.ld32(root + 4));
    uint32_t node = g.ld32(root + 8);
    auto listOf = [&](uint32_t n) { return g.ld32(g.ld32(n + 0x1C) + 8); };
    auto fail = [&]() {
        g.st32(frame.at(0), 1);
        g.st32(frame.at(4), jal(rdram, ctx, runtime, 0x24A120u, {0x20}));
        jal(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
        ret(ctx, 0x20);
    };
    for (;;)
    {
        const uint32_t items = g.ld32(node) + 0x20;
        for (uint32_t i = 0, off = 0; i < g.ld32(items); ++i, off += 0xC)
        {
            const uint32_t item = g.ld32(items + 4) + off;
            if (g.ld32(item + 4) == 0)
                continue;
            setReg(ctx, 8, node);
            jal(rdram, ctx, runtime, 0x304EE0u, {listOf(node), g.ld32(item), 0, 1});
            if (reg64(ctx, 2) == 0)
            {
                fail();
                return;
            }
        }
        for (uint32_t link = 0; link < g.ld32(node + 4); ++link)
        {
            const uint32_t index = g.ld32(g.ld32(node + 8) + link * 4);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t other = g.ld32(g.ld32(frame.at(0x10)) + 8) + index * 0x28;
            const uint32_t desc = g.ld32(g.ld32(node) + 0x30) + link * 0xC;
            if (g.ld32(listOf(other)) == 0)
                continue;
            g.st32(frame.at(0x18), 1u << (link & 31));
            for (uint32_t j = 0, off = 0; j < g.ld32(listOf(other)); ++j, off += 0x24)
            {
                const uint32_t entry = g.ld32(listOf(other) + 0xC) + off;
                jal(rdram, ctx, runtime, 0x305020u, {items, g.ld32(entry)});
                const uint64_t slot = reg64(ctx, 2);
                const uint32_t mode = slot != ~0ull ? g.ld32(g.ld32(desc + 4) + static_cast<uint32_t>(slot) * 4) : g.ld32(desc + 8);
                if (mode == 2)
                    continue;
                uint32_t match;
                if (mode == 0)
                {
                    match = jal(rdram, ctx, runtime, 0x304EA0u, {listOf(node), g.ld32(entry)});
                    if (reg64(ctx, 2) == 0)
                        continue;
                }
                else
                {
                    setReg(ctx, 8, node);
                    match = jal(rdram, ctx, runtime, 0x304EE0u, {listOf(node), g.ld32(entry), 0, 1});
                    if (reg64(ctx, 2) == 0)
                    {
                        fail();
                        return;
                    }
                }
                g.st32(match + 0x18, g.ld32(match + 0x18) | g.ld32(frame.at(0x18)));
            }
        }
        const uint32_t left = g.ld32(frame.at(0x14)) - 1;
        g.st32(frame.at(0x14), left);
        node += 0x28;
        if (left == 0)
            break;
    }
    ret(ctx, 0);
}
