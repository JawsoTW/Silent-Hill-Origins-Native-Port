// 0x2D50D8 BuildEdgeHashTable(table, list): fills the hash table (buckets +0, bucket count +4, a power of two;
// entries +0xC, 0x28 bytes each) from the nodes of the list (count +4, items +0x10, 0x28 bytes each; an item whose
// +0x18 has a low bit set is skipped; its nodes start at +4 and are chained by +0xDC). The buckets are cleared first
// (a count above 0x7FFFFFFF makes the game's unrolled loop run on in groups of four, copied as is). Each node takes the next entry: its two edge references
// (+0xB4 owner / +0xB8 index and +0xBC / +0xC0, 8 bytes each) go to +0 / +8, its point (+0..+8) to +0x14..+0x1C,
// and +0x20 gets the node's distance: dot(point, plane +0x00) when the first owner's set (owner +0x24, its bit
// words +0x60) has the bit of the owner's id (+0x20), otherwise -dot(point, plane +0x20) (plane = node +0xB0; also
// when the first index is 0xFFFF or the owner has no set); a distance below 0 is stored as 0. An edge key is
// (owner id << 5) + index, or index + 0x1FFFE0 when the index is 0xFFFF; the bucket is
// (key1 * 0x3FFD + key2) & (count - 1), and the entry is pushed onto it (next +0x24). Returns table.
// 0x40-byte frame: s3..s0 +0..+0x30 (saved, not used).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D50D8, BuildEdgeHashTable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = reg(ctx, 4), list = reg(ctx, 5);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x30, 0x20, 0x10, 0x00}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint32_t buckets = g.ld32(table + 4u);
    if (buckets != 0)
    {
        const uint32_t first = g.ld32(table);
        if (static_cast<int32_t>(buckets) > 0)
            for (uint32_t i = 0; i < buckets; ++i)
                g.st32(first + i * 4u, 0);
        else // the game's unrolled loop: one word, then groups of four while the index is below the count
        {
            g.st32(first, 0);
            for (uint32_t i = 1; i < buckets; i += 4u)
                for (uint32_t w = 0; w < 4; ++w)
                    g.st32(first + (i + w) * 4u, 0);
        }
    }
    const auto edgeKey = [&](uint32_t ref) {
        const uint32_t index = g.ld16(ref + 4u);
        if (index == 0xFFFFu)
            return index + 0x1FFFE0u;
        return (static_cast<uint32_t>(g.ld16(g.ld32(ref) + 0x20u)) << 5) + index;
    };
    const auto dot = [&](uint32_t p, uint32_t q) {
        return add_s(add_s(mul_s(g.ldf(p), g.ldf(q)), mul_s(g.ldf(p + 4u), g.ldf(q + 4u))),
                     mul_s(g.ldf(p + 8u), g.ldf(q + 8u)));
    };
    uint32_t used = 0;
    bool any = false;
    float f0 = 0.0f;
    for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
    {
        const uint32_t item = g.ld32(list + 0x10u) + i * 0x28u;
        if ((g.ld32(item + 0x18u) & 3u) != 0)
            continue;
        for (uint32_t node = g.ld32(item + 4u); node != 0; node = g.ld32(node + 0xDCu))
        {
            const uint32_t entry = g.ld32(table + 0xCu) + used * 0x28u;
            ++used;
            const uint32_t key1 = edgeKey(node + 0xB4u), key2 = edgeKey(node + 0xBCu);
            const uint32_t bucket = (key1 * 0x3FFDu + key2) & (g.ld32(table + 4u) - 1u);
            const uint32_t heads = g.ld32(table);
            const auto copy = [&](uint32_t to, uint32_t from, uint32_t words) {
                for (uint32_t w = 0; w < words; ++w)
                    g.st32(to + w * 4u, g.ld32(from + w * 4u));
            };
            copy(entry, node + 0xB4u, 2);
            copy(entry + 8u, node + 0xBCu, 2);
            const uint32_t p0 = g.ld32(node), p1 = g.ld32(node + 4u), p2 = g.ld32(node + 8u);
            g.st32(entry + 0x14u, p0);
            g.st32(entry + 0x18u, p1);
            g.st32(entry + 0x1Cu, p2);
            const uint32_t head = heads + bucket * 4u;
            bool inSet = false;
            if (g.ld16(node + 0xB8u) != 0xFFFFu)
            {
                const uint32_t owner = g.ld32(node + 0xB4u);
                if (const uint32_t set = g.ld32(owner + 0x24u); set != 0)
                {
                    const uint32_t id = g.ld16(owner + 0x20u);
                    inSet = (g.ld32(g.ld32(set + 0x60u) + (id >> 5) * 4u) & (1u << (id & 31u))) != 0;
                }
            }
            const uint32_t plane = g.ld32(node + 0xB0u);
            g.stf(entry + 0x20u, inSet ? dot(node, plane) : neg_s(dot(node, plane + 0x20u)));
            f0 = g.ldf(entry + 0x20u);
            any = true;
            if (lt_s(f0, 0.0f))
                g.st32(entry + 0x20u, 0);
            g.st32(entry + 0x24u, g.ld32(head));
            g.st32(head, entry);
        }
    }
    if (any)
        ctx->f[0] = f0;
    setReg(ctx, 2, table);
    retVoid(ctx);
}
