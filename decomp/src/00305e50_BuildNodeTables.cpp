// 0x305E50 BuildNodeTables (obj, desc): counts from 0x305CD8() and 0x305C08(desc, 0, 0); the work heap (0x303370 / 0x3033E8) is cleared
// (0x3124F4); obj +0x14 gets a table of (obj +0xC - 1) * 0x1C + 0x30 bytes (its +2 = the 16-bit count, +4 = obj), obj +0x10
// = 0 and 0x305C08(desc, 0x305E00, &pairs) fills a list of (key, value) pairs; each node (obj +4 of them, 0x28 bytes from
// +8) gets tables (+0xC of obj +0xC words, +0x10 of one more, +0x18 of definition +0x20 words, +0x14 of definition +0x34
// bytes); every entry of the node's list is matched to its pair by key (+0xC table by slot +0x1C), its +0x18 copied to
// +0x10 table (+4 by slot) and ANDed into +0x10 word 0; every definition item (0xC bytes from +0x24) gets the index of the
// first +0xC entry with its key in the +0x18 table (-1: none); obj +0x1C gets 0xC bytes per counted item; 0x305D38(obj)
#include "decomp_d.h"

PS2X_DECOMP(0x305E50, BuildNodeTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    const uint32_t items = jal(rdram, ctx, runtime, 0x305CD8u);
    const uint32_t pairCount = jal(rdram, ctx, runtime, 0x305C08u, {desc, 0, 0});
    const uint32_t heapEnd = jal(rdram, ctx, runtime, 0x303370u, {0});
    const uint32_t heap = jal(rdram, ctx, runtime, 0x3033E8u, {0});
    jal(rdram, ctx, runtime, 0x3124F4u, {heap, 0, heapEnd - heap});
    auto alloc = [&](uint32_t bytes) { return jal(rdram, ctx, runtime, 0x3033E8u, {bytes}); };
    const uint32_t table = alloc((g.ld32(obj + 0xC) - 1) * 0x1C + 0x30);
    const uint16_t count16 = g.ld16(obj + 0xC);
    g.st32(obj + 0x14, table);
    g.st16(table + 2, count16);
    g.st32(g.ld32(obj + 0x14) + 4, obj);
    g.st32(obj + 0x10, 0);
    g.st32(frame.at(0), 0);
    jal(rdram, ctx, runtime, 0x305C08u, {desc, 0x305E00u, frame.at(0)});
    for (uint32_t n = 0; n < g.ld32(obj + 4); ++n)
    {
        const uint32_t node = g.ld32(obj + 8) + n * 0x28;
        uint32_t words = g.ld32(obj + 0xC);
        if (words != 0)
        {
            g.st32(node + 0xC, alloc(words << 2));
            words = g.ld32(obj + 0xC);
        }
        g.st32(node + 0x10, alloc((words + 1) << 2));
        uint32_t def = g.ld32(node);
        const uint32_t defItems = g.ld32(def + 0x20);
        if (defItems != 0)
        {
            g.st32(node + 0x18, alloc(defItems << 2));
            def = g.ld32(node);
        }
        const uint32_t bytes = g.ld32(def + 0x34);
        if (bytes != 0)
            g.st32(node + 0x14, alloc((bytes + 3) & ~3u));
        // every entry of the node's list: its pair by key and its mask
        uint64_t mask = ~0ull;
        uint32_t list = g.ld32(g.ld32(node + 0x1C) + 8);
        for (uint32_t j = 0; j < g.ld32(list);)
        {
            const uint32_t entry = j < g.ld32(list) ? g.ld32(list + 0xC) + j * 0x24 : 0;
            const uint32_t slot = g.ld32(entry + 0x1C);
            const uint32_t slots = g.ld32(node + 0xC);
            uint32_t pair = 0, k = 0;
            if (pairCount != 0)
            {
                const uint32_t pairs = g.ld32(frame.at(0)), key = g.ld32(entry);
                if (g.ld32(pairs) == key)
                    pair = pairs;
                else
                    for (k = 1; k < pairCount; ++k)
                        if (g.ld32(pairs + k * 8) == key)
                        {
                            pair = pairs + k * 8;
                            break;
                        }
            }
            setReg(ctx, 6, k);      // the game's registers after this entry (seen by the next call)
            setReg(ctx, 8, entry);
            setReg(ctx, 9, j + 1);
            setReg(ctx, 11, slots);
            g.st32(slots + slot * 4, pair);
            ++j;
            g.st32(g.ld32(node + 0x10) + g.ld32(entry + 0x1C) * 4 + 4, g.ld32(entry + 0x18));
            mask &= sext(g.ld32(entry + 0x18));
            list = g.ld32(g.ld32(node + 0x1C) + 8);
        }
        g.st32(g.ld32(node + 0x10), static_cast<uint32_t>(mask));
        setReg(ctx, 5, g.ld32(node + 0x1C));
        setReg64(ctx, 10, mask);
        setReg(ctx, 7, 0);
        // every definition item: the first slot holding its key
        for (uint32_t k = 0; k < g.ld32(g.ld32(node) + 0x20); ++k)
        {
            setReg64(ctx, 10, ~0ull);
            setReg(ctx, 11, 0xC);
            g.st32(g.ld32(node + 0x18) + k * 4, 0xFFFFFFFFu);
            uint32_t s = 0;
            for (; s < g.ld32(obj + 0xC); ++s)
            {
                const uint32_t pair = g.ld32(g.ld32(node + 0xC) + s * 4);
                if (pair == 0)
                    continue;
                setReg(ctx, 5, g.ld32(pair));
                if (g.ld32(pair) == g.ld32(g.ld32(g.ld32(node) + 0x24) + k * 0xC))
                {
                    g.st32(g.ld32(node + 0x18) + k * 4, s);
                    break;
                }
            }
            setReg(ctx, 6, s);
            setReg(ctx, 8, k * 4);
            setReg(ctx, 9, k + 1);
            setReg(ctx, 7, k + 1);
        }
    }
    if (items != 0)
        g.st32(obj + 0x1C, alloc(items * 0xC));
    jal(rdram, ctx, runtime, 0x305D38u, {obj});
    ret(ctx, 0);
}
