// 0x3052E0 LinkNodeEntries (root): for each node from the last one back (root +4 of them, 0x28 bytes from +8): its definition's items
// (+0 -> +0x20 count, +0x24 items of 0xC bytes) must have keys (error 0x1F) that differ (error 0x1E); the node gets its
// list (0x304E28(node, 0x303470(root)) into +0x1C -> +8; none: error 0x20); for each link (+4 of them, node indices at +8,
// -1 none; descriptions of 0xC bytes at definition +0x30) every entry of the linked node's list gets a mode from the
// description (0x305020(items, key) picks +4[slot], -1 the default +8): 0 makes an entry (0x304EE0; none: error 0x20),
// 1 is only allowed for entries in use... (+4 = 1 and another mode: error 0x1D), 2 calls 0x305060(root, other, key);
// then every definition item with a value (+0x28 table) gets an entry (0x304EE0(list, key, value, owner, node)); errors
// are reported (0x24A120(code, ...) / 0x24A068) and returned; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x3052E0, LinkNodeEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t root = arg(ctx, 0);
    g.st32(frame.at(0x10), root);
    g.st32(frame.at(0x14), g.ld32(root + 4));
    uint32_t node = g.ld32(root + 8) + g.ld32(frame.at(0x14)) * 0x28 - 0x28;
    auto report = [&](uint32_t code) {
        g.st32(frame.at(4), jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
        ret(ctx, code);
    };
    for (;;)
    {
        const uint32_t def = g.ld32(node);
        const uint32_t items = def + 0x20;
        setReg(ctx, 5, def);
        // the definition's item keys: present and all different
        if (g.ld32(def + 0x20) != 0)
        {
            setReg(ctx, 9, 1);
            setReg(ctx, 10, 0xC);
            setReg(ctx, 11, 0xC);
        }
        for (uint32_t i = 0; i < g.ld32(def + 0x20); ++i)
        {
            const uint32_t key = g.ld32(g.ld32(def + 0x24) + i * 0xC);
            setReg(ctx, 6, key);
            if (key == 0)
            {
                g.st32(frame.at(0), 1);
                setReg(ctx, 6, i);
                setReg(ctx, 5, g.ld32(g.ld32(node)));
                report(0x1F);
                return;
            }
            setReg(ctx, 8, i + 1);
            if (i + 1 < g.ld32(def + 0x20))
                setReg(ctx, 7, 1);
            for (uint32_t j = i + 1; j < g.ld32(def + 0x20); ++j)
                if (g.ld32(g.ld32(def + 0x24) + j * 0xC) == key)
                {
                    g.st32(frame.at(0), 1);
                    setReg(ctx, 6, g.ld32(key));
                    setReg(ctx, 5, g.ld32(g.ld32(node)));
                    report(0x1E);
                    return;
                }
        }
        const uint32_t made = jal(rdram, ctx, runtime, 0x303470u, {g.ld32(frame.at(0x10))});
        const uint32_t list = jal(rdram, ctx, runtime, 0x304E28u, {node, made});
        g.st32(g.ld32(node + 0x1C) + 8, list);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(frame.at(0), 1);
            report(0x20);
            return;
        }
        // links: every entry of the linked node's list, by its mode
        for (uint32_t link = 0; link < g.ld32(node + 4); ++link)
        {
            const uint32_t index = g.ld32(g.ld32(node + 8) + link * 4);
            setReg(ctx, 5, 0x28);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t base = g.ld32(g.ld32(frame.at(0x10)) + 8);
            const uint32_t other = base + index * 0x28;
            const uint32_t descs = g.ld32(g.ld32(node) + 0x30);
            const uint32_t desc = descs + link * 0xC;
            setReg(ctx, 7, base);
            setReg(ctx, 6, descs);
            for (uint32_t j = 0; j < g.ld32(g.ld32(g.ld32(other + 0x1C) + 8)); ++j)
            {
                setReg(ctx, 6, g.ld32(other + 0x1C));
                const uint32_t entry = g.ld32(g.ld32(g.ld32(other + 0x1C) + 8) + 0xC) + j * 0x24;
                jal(rdram, ctx, runtime, 0x305020u, {items, g.ld32(entry)});
                const uint64_t slot = reg64(ctx, 2);
                const uint32_t mode = slot != ~0ull ? g.ld32(g.ld32(desc + 4) + static_cast<uint32_t>(slot) * 4) : g.ld32(desc + 8);
                if (mode == 0)
                {
                    const uint32_t owner = g.ld32(node + 0x1C);
                    setReg(ctx, 8, g.ld32(entry + 0x20));
                    jal(rdram, ctx, runtime, 0x304EE0u, {g.ld32(owner + 8), g.ld32(entry), g.ld32(entry + 4), g.ld32(owner)});
                    if (reg64(ctx, 2) == 0)
                    {
                        g.st32(frame.at(0), 1);
                        report(0x20);
                        return;
                    }
                    continue;
                }
                if (g.ld32(entry + 4) == 1)
                {
                    setReg(ctx, 8, link);
                    if (mode == 1)
                        continue;
                    g.st32(frame.at(0), 1);
                    const uint32_t ownerDef = g.ld32(node);
                    setReg(ctx, 5, g.ld32(g.ld32(entry)));
                    setReg(ctx, 6, g.ld32(g.ld32(g.ld32(entry + 0x20))));
                    setReg(ctx, 7, g.ld32(ownerDef));
                    setReg(ctx, 9, g.ld32(desc));
                    setReg(ctx, 10, ownerDef);
                    report(0x1D);
                    return;
                }
                if (mode == 2)
                    jal(rdram, ctx, runtime, 0x305060u, {g.ld32(frame.at(0x10)), other, g.ld32(entry)});
            }
        }
        // the definition's items with a value get entries of their own
        for (uint32_t i = 0; i < g.ld32(items); ++i)
        {
            const uint32_t value = g.ld32(g.ld32(items + 8) + i * 4);
            setReg(ctx, 6, value);
            setReg(ctx, 8, node);
            if (value == 0)
                continue;
            const uint32_t owner = g.ld32(node + 0x1C);
            jal(rdram, ctx, runtime, 0x304EE0u, {g.ld32(owner + 8), g.ld32(g.ld32(items + 4) + i * 0xC), value, g.ld32(owner)});
            if (reg64(ctx, 2) == 0)
            {
                g.st32(frame.at(0), 1);
                report(0x20);
                return;
            }
        }
        const uint32_t left = g.ld32(frame.at(0x14)) - 1;
        node -= 0x28;
        g.st32(frame.at(0x14), left);
        if (left == 0)
            break;
    }
    ret(ctx, 0);
}
