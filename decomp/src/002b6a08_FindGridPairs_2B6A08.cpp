// 0x2B6A08 FindGridPairs_2B6A08(grid, box, id): links object id to every object in the grid's octree whose box
// overlaps box (boxes: max xyz at +0, min xyz at +0x10). Walks the tree from node 0 with the root box (grid
// +0x7FE0) on a stack queue of 32-byte boxes (sp +0) and u16 nodes (sp +0x2800). For each node it scans the node's
// own object list (the word at grid +0x981C + 0x14 * node, low 10 bits; slots at +0x881E, next at +0x8820, 0x3FF
// ends), then splits the node's box at c1 = min * w1 + max * w0 and c2 = max * w1 + min * w0 (w1 gp -0x7EB4, w0 gp
// -0x7EB0), keeps the octants the box reaches (octant bit 0 set = the upper x half, 1 = y, 2 = z) and for each
// child halfword (+0x9820 + 0x14 * node + 2 * i): bit 15 set = an object list to scan, else a child node pushed
// with its octant's box. Each object tested counts gp -0x7610; an overlapping one not marked in the pair bit table
// (grid +0xC018: bit table[id] * stride + table[other], u16 table at +0xB810) counts gp -0x760C and goes to
// LinkPair_2B7D28 (grid +0xC010 word, id, other). The t registers the game keeps on the stack around each call are
// written there as well, and f0, the FPU condition, lo and hi are left as the game leaves them. v0 = 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B6A08, FindGridPairs_2B6A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0), box = arg(ctx, 1), id = arg(ctx, 2) & 0xFFFF;
    const uint32_t base = grid + 0x8000, gp = reg(ctx, 28);
    const uint64_t grid64 = reg64(ctx, 4); // t0 is a copy of the whole a0
    // the upper 64 bits of the t registers saved below (nothing here changes them)
    uint64_t up[26];
    for (int n = 8; n < 26; ++n)
        std::memcpy(&up[n], reinterpret_cast<const uint8_t *>(&ctx->r[n]) + 8, 8);
    const Frame frame(ctx, 0x2C30);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto sq = [&](uint32_t o, uint64_t low, int n) { g.st64(at(o), low); g.st64(at(o) + 8, up[n]); };
    auto copy16 = [&](uint32_t to, uint32_t from) { g.st64(to, g.ld64(from)); g.st64(to + 8, g.ld64(from + 8)); };
    auto bump = [&](uint32_t a, int32_t by) { g.st32(a, g.ld32(a) + static_cast<uint32_t>(by)); };
    // mult rd / madd rd: the EE's 3-operand forms, which also set lo and hi
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto madd = [&](uint32_t a, uint32_t b) {
        const uint64_t hiLo = static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32;
        const uint64_t acc = hiLo | static_cast<uint32_t>(ctx->lo);
        setLoHi(acc + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    const float w1 = g.ldf(gp - 0x7EB4), w0 = g.ldf(gp - 0x7EB0);
    g.st32(at(0x2AC8), grid + 0x981C);
    copy16(at(0), grid + 0x7FE0);
    copy16(at(0x10), grid + 0x7FF0);
    g.st32(at(0x2ACC), id * 2);
    g.st32(at(0x2AC0), 1); // boxes queued
    g.st32(at(0x2AD8), at(0x2800));
    g.st16(at(0x2800), 0);
    g.st32(at(0x2ADC), at(0x10));
    g.st32(at(0x2AE0), 2);    // node stack offset (just past the top)
    g.st32(at(0x2AE4), 0x20); // box queue offset
    uint32_t boxTop = at(0x20), nodeTop = at(0x2802);
    // scan an object list; f0 is the last value the overlap test loaded, and stays as the call leaves it
    auto scan = [&](uint32_t head, auto &&save) {
        auto le = [&](float a, float b) { return setCC(ctx, FPU_C_LE_S(a, b)); };
        for (uint32_t k = head; k != 0x3FF; k = g.ld16(base + 0x820 + 4 * k))
        {
            const uint32_t other = g.ld16(base + 0x81E + 4 * k) & 0x3FF;
            bump(gp - 0x7610, 1);
            const uint32_t ob = grid + 32 * other;
            ctx->f[0] = g.ldf(ob + 0x10);
            if (!le(ctx->f[0], g.ldf(box + 0x0)))
                continue;
            ctx->f[0] = g.ldf(ob + 0x0);
            if (!le(g.ldf(box + 0x10), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(box + 0x4);
            if (!le(g.ldf(ob + 0x14), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(ob + 0x4);
            if (!le(g.ldf(box + 0x14), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(box + 0x8);
            if (!le(g.ldf(ob + 0x18), ctx->f[0]))
                continue;
            ctx->f[0] = g.ldf(box + 0x18);
            if (!le(ctx->f[0], g.ldf(ob + 0x8)))
                continue;
            const uint32_t table = g.ld32(base + 0x4018);
            if (table != 0)
            {
                const uint32_t bit = mult(g.ld16(base + 0x3810 + g.ld32(at(0x2ACC))), g.ld32(table + 4)) +
                                     g.ld16(base + 0x3810 + 2 * other);
                if (g.ld32(table + 0xC + 4 * (bit >> 5)) & (1u << (bit & 0x1F)))
                    continue; // already a pair
            }
            bump(gp - 0x760C, 1);
            save();
            call(rdram, ctx, runtime, 0x2B7D28u, {g.ld32(base + 0x4010), id, other, table});
        }
    };
    do
    {
        // pop a node and its box
        boxTop -= 0x20;
        nodeTop -= 2;
        bump(at(0x2AE0), -2);
        bump(at(0x2AE4), -0x20);
        copy16(at(0x2AA0), boxTop);        // max
        bump(at(0x2AC0), -1);
        copy16(at(0x2AB0), boxTop + 0x10); // min
        ctx->lo = sext(g.ld32(at(0x2AC8)));
        const uint32_t node = g.ld16(nodeTop);
        const uint32_t word = madd(node, 0x14); // grid + 0x981C + 0x14 * node
        g.st32(at(0x2AC4), node);
        if (const uint32_t head = g.ld16(word) & 0x3FF; head != 0x3FF)
            scan(head, [&] {
                sq(0x2AF0, grid64, 8);
                sq(0x2B20, sext(boxTop), 11);
                sq(0x2B30, sext(nodeTop), 12);
                sq(0x2B60, id, 15);
            });
        // the split points and the octants the box reaches
        float mx[3], mn[3], c1[3], c2[3];
        for (int k = 0; k < 3; ++k)
        {
            mx[k] = g.ldf(at(0x2AA0) + 4 * k);
            mn[k] = g.ldf(at(0x2AB0) + 4 * k);
            c1[k] = FPU_ADD_S(FPU_MUL_S(mn[k], w1), FPU_MUL_S(mx[k], w0));
            g.stf(at(0x2A90) + 4 * k, c1[k]);
        }
        for (int k = 0; k < 3; ++k)
        {
            c2[k] = FPU_ADD_S(FPU_MUL_S(mx[k], w1), FPU_MUL_S(mn[k], w0));
            g.stf(at(0x2A80) + 4 * k, c2[k]);
        }
        uint32_t octants = 0xFF;
        static const uint32_t kHigh[3] = {0x55, 0x33, 0x0F}, kLow[3] = {0xAA, 0xCC, 0xF0}; // per axis
        for (int k = 0; k < 3; ++k)
        {
            ctx->f[0] = g.ldf(box + 0x10 + 4 * k);
            if (setCC(ctx, FPU_C_LT_S(c2[k], ctx->f[0])))
                octants &= kLow[k]; // the box is above the split: upper halves only
            ctx->f[0] = g.ldf(box + 4 * k);
            if (setCC(ctx, FPU_C_LT_S(ctx->f[0], c1[k])))
                octants &= kHigh[k]; // below it: lower halves only
        }
        g.st32(at(0x2AD0), base);
        g.st32(at(0x2AD4), id * 2);
        uint32_t pushNode = g.ld32(at(0x2AE0)) + g.ld32(at(0x2AD8));
        uint32_t pushBox = g.ld32(at(0x2ADC)) + g.ld32(at(0x2AE4)); // the min half of the next queue entry
        for (uint32_t i = 0; i < 8; ++i)
        {
            if (!(octants >> i & 1))
                continue;
            const uint32_t childAt = g.ld32(at(0x2AD0)) + 0x1820 + 2 * i + mult(g.ld32(at(0x2AC4)), 0x14);
            const uint32_t child = g.ld16(childAt);
            if (child & 0x8000)
            {
                if (const uint32_t head = child & 0x3FF; head != 0x3FF)
                    scan(head, [&] {
                        sq(0x2AF0, grid64, 8);
                        sq(0x2B00, sext(base + 0x81E), 9);
                        sq(0x2B10, sext(pushNode), 10);
                        sq(0x2B20, sext(boxTop), 11);
                        sq(0x2B30, sext(nodeTop), 12);
                        sq(0x2B40, 0x3FF, 13);
                        sq(0x2B50, 1, 14);
                        sq(0x2B60, id, 15);
                        sq(0x2B70, i + 1, 25);
                    });
                continue;
            }
            // a child node: its octant's box (bit set = the upper part, from the split point)
            auto w = [](uint32_t b) { return FPU_CVT_S_W(b); };
            const uint32_t j = 7 - i;
            for (int k = 0; k < 3; ++k)
            {
                const uint32_t b = i >> k & 1;
                const float low = FPU_MUL_S(g.ldf(at(0x2AB0) + 4 * k), w(1 - b));
                g.stf(pushBox + 4 * k, FPU_ADD_S(low, FPU_MUL_S(g.ldf(at(0x2A90) + 4 * k), w(b))));
            }
            g.st16(pushNode, child);
            pushNode += 2;
            nodeTop += 2;
            boxTop += 0x20;
            bump(at(0x2AE0), 2);
            bump(at(0x2AE4), 0x20);
            bump(at(0x2AC0), 1);
            for (int k = 0; k < 3; ++k)
            {
                const uint32_t b = j >> k & 1;
                const float high = FPU_MUL_S(g.ldf(at(0x2A80) + 4 * k), w(b));
                g.stf(pushBox - 0x10 + 4 * k, FPU_ADD_S(FPU_MUL_S(g.ldf(at(0x2AA0) + 4 * k), w(1 - b)), high));
                if (k == 2)
                    ctx->f[0] = high;
            }
            pushBox += 0x20;
        }
    } while (static_cast<int32_t>(g.ld32(at(0x2AC0))) > 0);
    ret(ctx, 0);
}
