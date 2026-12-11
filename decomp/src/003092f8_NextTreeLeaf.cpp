// 0x3092F8 NextTreeLeaf (query, start, count, mask): the next leaf of a box query down a binary tree (query +0 the tree, its
// +0x20 the nodes: 16 bytes, two 8-byte child records each: +1 a leaf's count or 0xFF for an inner record, +2 the
// first item or the child node's index; a node's +0 low bits pick the axis, +4 / +0xC its two children's limits); the
// query's stack of (record, axis mask) pairs ends at +0x144 and is popped first. An inner record with mask 0 answers
// the whole subtree as one range (first leaf's start, last leaf's start + count - first start, mask 0); with a mask
// the box (query +4 / +0x10 / +0x1C / +0x28 by axis) picks one child or both (the second pushed, each clearing its own
// mask bits as the box covers that side). A leaf record answers its start, count and the entry's mask
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x3092F8, NextTreeLeaf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t query = arg(ctx, 0), startOut = arg(ctx, 1), countOut = arg(ctx, 2), maskOut = arg(ctx, 3);
    auto isInner = [&](uint32_t record) { return g.ld8(record + 1) == 0xFF; };
    auto child = [&](uint32_t base, uint32_t record) { return base + g.ld16(record + 2) * 16; };
    // pop
    uint32_t entry = g.ld32(query + 0x144) - 8;
    uint32_t record = g.ld32(entry);
    g.st32(query + 0x144, entry);
    while (isInner(record))
    {
        const uint32_t top = g.ld32(query + 0x144);
        const uint32_t tree = g.ld32(query);
        if (g.ld32(top + 4) == 0)
        {
            // the whole subtree: its first and last leaves
            const uint32_t base = g.ld32(tree + 0x20);
            const uint32_t node = child(base, record);
            uint32_t first = node;
            while (isInner(first))
                first = child(base, first);
            uint32_t last = node + 8;
            const uint32_t firstStart = g.ld16(first + 2);
            while (isInner(last))
                last = child(g.ld32(tree + 0x20), last) + 8;
            g.st16(startOut, firstStart);
            const uint32_t n = g.ld16(last + 2) + g.ld8(last + 1) - g.ld16(first + 2);
            g.st16(countOut, n);
            g.st32(maskOut, 0);
            ret(ctx, n);
            return;
        }
        const uint32_t node = child(g.ld32(tree + 0x20), record);
        const uint32_t axis = g.ld8(node) & 0xC; // axis * 4
        const uint32_t box = axis + query;
        const float lowLimit = g.ldf(node + 0xC);
        ctx->f[0] = g.ldf(box + 4); // f0 keeps the last box limit loaded
        if (setCC(ctx, lt_s(ctx->f[0], lowLimit)))
            g.st32(top, node); // only the first child
        else
        {
            const float highLimit = g.ldf(node + 4);
            g.st32(top, node + 8); // the second child ...
            ctx->f[0] = g.ldf(box + 0x10);
            if (setCC(ctx, le_s(ctx->f[0], highLimit)))
            {
                // ... and the first, pushed above it
                const float boxHigh = ctx->f[0] = g.ldf(box + 0x1C);
                const uint32_t pushed = top + 8;
                const uint32_t mask = g.ld32(pushed - 4);
                g.st32(top + 8, node);
                g.st32(query + 0x144, pushed);
                g.st32(pushed + 4, mask);
                if (setCC(ctx, le_s(highLimit, boxHigh)))
                    g.st32(pushed + 4, mask & ~(2u << (axis >> 1)));
                const float low = g.ldf(node + 0xC);
                ctx->f[0] = g.ldf(box + 0x28);
                if (setCC(ctx, le_s(ctx->f[0], low)))
                {
                    const uint32_t p = g.ld32(query + 0x144);
                    g.st32(p - 4, g.ld32(p - 4) & ~(1u << (axis >> 1)));
                }
            }
        }
        entry = g.ld32(query + 0x144);
        record = g.ld32(entry);
    }
    const uint32_t start = g.ld16(record + 2);
    const uint32_t mask = g.ld32(entry + 4);
    g.st16(startOut, start);
    g.st32(maskOut, mask);
    g.st16(countOut, g.ld8(record + 1));
    ret(ctx, start);
}
