// 0x2C2198 SplitBlocks_2C2198(world): splits the solver's blocks (world +0xD4, +0xC8 of them, 0x28 each) into
// pieces whose rows fit. World +0xE4 = the bins (0x4C each, one per body of a block), +0xE8 a table from body id
// (u16 +0x20) to bin, +0xEC the node store, +0xF0 a scratch joint list, +0x44 the row budget; gp-0x7048 (u16, the
// rows one slot holds) = 0x28. For each block not flagged (+0x18 bit 0; +0 bodies, +4 contacts chained through
// +0xDC, +8 joints, +0xC / +0x10 their counts), the bodies' parts (body +0x10 rows of 0xC, the part at +4; part
// +0x26 / +0x28 rows, +0x2A words) count the rows of their joints (CountDrawPasses_2BDEC0) and contacts ((3 x
// points + 3) / 4, points at +0xAC); a part over gp-0x7048 sheds contacts (beyond that many dropped, the others
// cut to the deepest point). Over the budget, or not fitting 4 slots or 0x155 words, the block is laid out by
// sets: bins joined through their joints (MergeBinSets_2C1CB8, union-find at bin +4), each set assigned
// (AssignToBins_2C1BF0; 0 ends the call with 0) and given a share; each contact's points cut to the shares and
// word room and its rows placed in the parts' slots (else dropped, gp-0x7558 = 1); contacts joining two sets merge
// them when they fit, else go to SplitContact_2C1E10; then each set gets a block (the first this one, the others
// appended), with its bodies, joints and contacts. Last, every block's parts are filled into 4 slots (block u16
// +0x20.. +0x26, +0x1C the total). Returns world. A both-ends-dead contact or a slot list that runs out without
// reaching the part makes the game's slot fit go round for good (copied).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: divu by 0 leaves lo all ones and the dividend in HI, and the break does not stop the game; the
// EE's break 7 traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2C2198, SplitBlocks_2C2198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const Frame frame(ctx, 0x170);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto limit = [&]() { return static_cast<uint32_t>(g.ld16(gp - 0x7048)); };
    auto mirror = [&](int r, uint32_t v) { setReg(ctx, r, v); }; // t1 t2 t3 as the game leaves them, for the calls
    auto add16 = [&](uint32_t a, uint32_t v) { g.st16(a, static_cast<uint16_t>(g.ld16(a) + v)); };
    const uint32_t bins = g.ld32(world + 0xE4), table = g.ld32(world + 0xE8);
    g.st32(at(0xA0), world);
    g.st32(at(0xA4), 0);
    g.st32(at(0xA8), bins);
    g.st16(gp - 0x7048, 0x28);
    g.st32(at(0xAC), table);
    const uint32_t blockCount = g.ld32(world + 0xC8);
    g.st32(at(0xB0), blockCount);
    // a body's part for row i (body +0x10: rows of 0xC, the part at +4)
    auto part = [&](uint32_t body, uint32_t i) { return g.ld32(g.ld32(body + 0x10) + 0xC * i + 4); };
    // the body is live: its bit (u16 +0x20) is set in its owner's mask (+0x24 -> +0x60)
    auto live = [&](uint32_t body) {
        const uint32_t owner = g.ld32(body + 0x24);
        if (owner == 0)
            return false;
        const uint32_t id = g.ld16(body + 0x20);
        return (g.ld32(g.ld32(owner + 0x60) + 4 * (id >> 5)) & (1u << (id & 31))) != 0;
    };
    auto liveEnd = [&](uint32_t obj, uint32_t end) { return g.ld16(obj + end + 4) != 0xFFFF && live(g.ld32(obj + end)); };
    // the bin's set root (bin +4 the parent), pointing the bins on the way straight at it
    auto find = [&](uint32_t bin) {
        uint32_t root = bin;
        while (g.ld32(root + 4) != 0)
            root = g.ld32(root + 4);
        while (bin != root)
        {
            const uint32_t next = g.ld32(bin + 4);
            g.st32(bin + 4, root);
            bin = next;
        }
        return root;
    };
    auto binOf = [&](uint32_t body) { return g.ld32(table + 4 * g.ld16(body + 0x20)); };
    auto setOf = [&](uint32_t obj, uint32_t end) { return find(binOf(g.ld32(obj + end))); };
    // fits need more rows into the 4 slots (node at nodes + 4k, room at frees + 4k) from target's slot (u16 +0x22) on:
    // a slot without room hands back the parts at its end (walking back through the nodes' +4) until there is room,
    // and they move on to the next slot; reaching target's own node moves target on as well
    auto place = [&](uint32_t target, uint32_t nodes, uint32_t frees, uint32_t need) {
        uint32_t k = g.ld16(target + 0x22);
        if (k >= 4)
            return false;
        const auto done = [&](bool ok) {
            mirror(9, frees + 4 * k);
            mirror(10, 4 * k);
            mirror(11, nodes + 4 * k);
            return ok;
        };
        uint32_t last = 0;
        while (k < 4)
        {
            uint32_t node = g.ld32(nodes + 4 * k), room = g.ld32(frees + 4 * k), passed = 0;
            if (node == 0)
                node = last;
            last = node;
            if (node == 0)
                continue; // (the game goes round this slot for good)
            g.st32(nodes + 4 * k, node);
            if (room >= need)
            {
                g.st32(frees + 4 * k, room - need);
                return done(true);
            }
            for (;;)
            {
                if (k == 3)
                    return done(false);
                const uint32_t p = g.ld32(node + 8);
                if (p == target)
                {
                    const uint32_t quads = g.ld16(target + 0x28);
                    g.st32(frees + 4 * k, room + quads);
                    need += passed + quads;
                    g.st32(nodes + 4 * k, g.ld32(node + 4));
                    ++k;
                    break;
                }
                const uint32_t quads = g.ld16(p + 0x28);
                node = g.ld32(node + 4);
                passed += quads;
                room += quads;
                if (node == 0)
                    break; // (the same slot again)
                g.st32(nodes + 4 * k, node);
                if (room < need)
                    continue;
                g.st32(frees + 4 * k, room - need);
                if (passed == 0)
                    return done(true);
                if (k >= 3)
                    return done(false);
                need = passed;
                ++k;
                break;
            }
        }
        return done(false);
    };
    for (uint32_t b = 0; b < blockCount; ++b)
    {
        g.st32(at(0xC0), 0x28 * b);
        const uint32_t block = g.ld32(world + 0xD4) + 0x28 * b;
        if (!(g.ld32(block + 0x18) & 1))
        {
            const uint32_t bodies = g.ld32(block), contacts = g.ld32(block + 4);
            uint32_t rows = 0; // s5
            g.st32(at(0xB8), 0); // a part went over the limit
            // 1. each body's bin: counters cleared, the table entry; its parts' counters cleared, then each of its joints'
            // passes (CountDrawPasses_2BDEC0, twice) added to the parts at both ends
            for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
            {
                const uint32_t body = g.ld32(bodies + 4 * i), bin = bins + 0x4C * i;
                g.st32(bin + 0x30, 0);
                g.st32(bin + 0x34, 0);
                g.st32(table + 4 * g.ld16(body + 0x20), bin);
                for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                {
                    const uint32_t p = part(body, k);
                    if (p != 0)
                    {
                        g.st16(p + 0x2A, 0);
                        g.st16(p + 0x26, 0);
                        g.st16(p + 0x28, 0);
                    }
                }
                for (uint32_t k = 0; k < g.ld16(body + 0x14); ++k)
                {
                    const uint32_t joint = g.ld32(g.ld32(body + 0x18) + 4 * k);
                    const uint32_t quads = (call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1}) + 3) >> 2;
                    const uint32_t passes = call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1});
                    for (const uint32_t idOff : {0x54u, 0x5Cu})
                    {
                        const uint32_t p = part(body, g.ld16(joint + idOff));
                        if (p == 0)
                            continue;
                        rows += quads;
                        add16(p + 0x26, quads);
                        add16(p + 0x28, quads);
                        add16(p + 0x2A, passes);
                    }
                }
            }
            // 2. the block's joints the same, for each live end (+0x50 body, u16 +0x54 its row, 0xFFFF none; +0x58/+0x5C)
            for (uint32_t k = 0; k < g.ld32(block + 0x10); ++k)
            {
                const uint32_t joint = g.ld32(g.ld32(block + 8) + 4 * k);
                const uint32_t quads = (call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1}) + 3) >> 2;
                const uint32_t passes = call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1});
                for (const uint32_t end : {0x50u, 0x58u})
                {
                    if (!liveEnd(joint, end))
                        continue;
                    rows += quads;
                    const uint32_t p = part(g.ld32(joint + end), g.ld16(joint + end + 4));
                    add16(p + 0x26, quads);
                    add16(p + 0x28, quads);
                    add16(p + 0x2A, passes);
                }
            }
            // 3. the contacts (chained through +0xDC; ends +0xB4/+0xB8 and +0xBC/+0xC0, +0xAC points): each live end adds
            // (3 x points + 3) / 4 to its part's +0x28 (flagging one over the limit) and that sum's multiple of 4 to
            // +0x2A; its bin counts the contact (+0x30) and the rows (+0x34)
            if (contacts != 0)
            {
                mirror(9, 0xFFFFFFFCu);
                mirror(10, limit());
                mirror(11, 0xC);
            }
            for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
            {
                for (const uint32_t end : {0xB4u, 0xBCu})
                {
                    if (!liveEnd(c, end))
                        continue;
                    const uint32_t body = g.ld32(c + end), n = 3 * g.ld32(c + 0xAC) + 3, quads = n >> 2;
                    const uint32_t p = part(body, g.ld16(c + end + 4));
                    rows += quads;
                    add16(p + 0x28, quads);
                    add16(p + 0x2A, n & ~3u);
                    if (limit() < g.ld16(p + 0x28))
                        g.st32(at(0xB8), 1);
                    const uint32_t bin = binOf(body);
                    g.st32(bin + 0x30, g.ld32(bin + 0x30) + 1);
                    g.st32(bin + 0x34, g.ld32(bin + 0x34) + quads);
                }
            }
            // 4. a part over the limit: its contacts are taken off again; once more of them than the limit, the rest are
            // dropped (points 0), the others keep just their deepest point (the least +0x18, moved to the front) and
            // count as one row on each live end
            if (g.ld32(at(0xB8)) != 0)
            {
                for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
                {
                    const uint32_t body = g.ld32(bodies + 4 * i);
                    for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                    {
                        const uint32_t p = part(body, k);
                        if (p == 0 || !(limit() < g.ld16(p + 0x28)))
                            continue;
                        uint32_t onPart = 0;
                        for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
                        {
                            const uint32_t points = g.ld32(c + 0xAC);
                            if (points == 0)
                                continue;
                            uint32_t other;
                            if (g.ld32(c + 0xB4) == body)
                            {
                                if (part(body, g.ld16(c + 0xB8)) != p)
                                    continue;
                                other = 0xBC;
                            }
                            else if (g.ld32(c + 0xBC) == body)
                            {
                                if (part(body, g.ld16(c + 0xC0)) != p)
                                    continue;
                                other = 0xB4;
                            }
                            else
                                continue;
                            const uint32_t n = 3 * points + 3, quads = n >> 2, words = n & ~3u;
                            ++onPart;
                            add16(p + 0x28, 0u - quads);
                            add16(p + 0x2A, 0u - words);
                            rows -= quads;
                            uint32_t otherPart = 0;
                            if (liveEnd(c, other))
                            {
                                rows -= quads;
                                otherPart = part(g.ld32(c + other), g.ld16(c + other + 4));
                                add16(otherPart + 0x28, 0u - quads);
                                add16(otherPart + 0x2A, 0u - words);
                            }
                            if (limit() < onPart)
                            {
                                g.st32(c + 0xAC, 0);
                                continue;
                            }
                            if (points >= 2)
                            {
                                // PS2RECOMP-QUIRK: c.lt.s
                                uint32_t deepest = 0;
                                float least = g.ldf(c + 0x18), depth = 0.0f;
                                for (uint32_t q = 1; q < points; ++q)
                                {
                                    depth = g.ldf(c + 0x18 + 0x28 * q);
                                    if (setCC(ctx, FPU_C_LT_S(depth, least)))
                                    {
                                        least = depth;
                                        deepest = q;
                                    }
                                }
                                ctx->f[0] = depth;
                                ctx->f[1] = least;
                                if (deepest != 0)
                                    for (uint32_t o = 0; o < 0x28; o += 4)
                                        g.st32(c + 0xC + o, g.ld32(c + 0xC + 0x28 * deepest + o));
                                g.st32(c + 0xAC, 1);
                            }
                            rows += 1;
                            const uint32_t keptWords = (3 * g.ld32(c + 0xAC) + 3) & ~3u;
                            add16(p + 0x28, 1);
                            add16(p + 0x2A, keptWords);
                            if (otherPart != 0)
                            {
                                ++rows;
                                add16(otherPart + 0x28, 1);
                                add16(otherPart + 0x2A, keptWords);
                            }
                        }
                    }
                }
            }
            // 5. it is laid out body by body (6-11) when the rows are over the world's budget (+0x44), or the parts'
            // +0x28 do not fit 4 slots of the limit each (in order, the first slot starting from what is at sp +0), or
            // their +0x2A come to 0x155 or more
            bool split = g.ld32(world + 0x44) < rows;
            mirror(9, split);
            if (!split && g.ld32(block + 0xC) != 0)
            {
                mirror(11, bodies);
                mirror(10, limit());
                uint32_t slots = 0, words = 0, slot = at(0);
                for (uint32_t i = 0; i < g.ld32(block + 0xC) && !split; ++i)
                {
                    const uint32_t body = g.ld32(bodies + 4 * i);
                    for (uint32_t k = 0; k < g.ld16(body + 0xC) && !split; ++k)
                    {
                        const uint32_t p = part(body, k);
                        words += g.ld16(p + 0x2A);
                        split = words >= 0x155;
                        if (limit() < g.ld32(slot) + g.ld16(p + 0x28))
                        {
                            slot += 4;
                            if (++slots >= 4)
                            {
                                split = true;
                                break;
                            }
                            g.st32(slot, 0);
                        }
                        g.st32(slot, g.ld32(slot) + g.ld16(p + 0x28));
                    }
                }
                mirror(9, split);
            }
            if (split)
            {
                const uint32_t bodyCount = g.ld32(block + 0xC);
                // 6. each body's bin gets a list of nodes for its parts (world +0xEC on, 0x10 each: +0 next, +4 previous,
                // +8 part, +0xC body): bin +0 the body, +0x28 the first node, +8 the last, +0x44 four times the parts'
                // +0x26 (and each part's +0x28 set back to its +0x26); +0x2C +0x38 +0x3C +4 +0x48 = 0, +0x40 = 1
                uint32_t node = g.ld32(world + 0xEC);
                g.st32(node + 4, 0);
                g.st32(node + 8, 0);
                g.st32(node, 0);
                uint32_t used = 0;
                for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
                {
                    const uint32_t body = g.ld32(bodies + 4 * i), bin = bins + 0x4C * i;
                    uint32_t prev = 0;
                    g.st32(bin + 0x28, node);
                    g.st32(bin + 0x44, 0);
                    g.st32(bin, body);
                    g.st32(bin + 0x38, 0);
                    g.st32(bin + 0x2C, 0);
                    g.st32(node + 4, 0);
                    for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                    {
                        g.st32(bin + 8, node);
                        g.st32(node + 8, part(body, k));
                        g.st32(node + 4, prev);
                        g.st32(node + 0xC, body);
                        g.st32(node, 0);
                        if (prev != 0)
                            g.st32(prev, node);
                        prev = node;
                        used += 0x10;
                        node = g.ld32(world + 0xEC) + used;
                        const uint32_t p = part(body, k);
                        const uint32_t quads = g.ld16(p + 0x26);
                        g.st16(p + 0x28, static_cast<uint16_t>(quads));
                        g.st32(bin + 0x44, g.ld32(bin + 0x44) + 4 * quads);
                    }
                    g.st32(bin + 0x3C, 0);
                    g.st32(bin + 0x40, 1);
                    g.st32(bin + 4, 0);
                    g.st32(bin + 0x48, 0);
                }
                // 7. the joints join their live ends' sets (MergeBinSets_2C1CB8 when both are live and apart; with
                // neither, the second end's set); the joint's +8 is that set, which counts it (+0x3C)
                const uint32_t jointCount = g.ld32(block + 0x10);
                g.st32(at(0xB4), bodyCount);
                for (uint32_t k = 0; k < jointCount; ++k)
                {
                    const uint32_t joint = g.ld32(g.ld32(block + 8) + 4 * k);
                    uint32_t set;
                    if (liveEnd(joint, 0x50) && liveEnd(joint, 0x58))
                    {
                        const uint32_t setA = setOf(joint, 0x50), setB = setOf(joint, 0x58);
                        set = setA == setB ? setB : call(rdram, ctx, runtime, 0x2C1CB8u, {setA, setB});
                    }
                    else
                        set = setOf(joint, liveEnd(joint, 0x50) ? 0x50 : 0x58);
                    g.st32(joint + 8, set);
                    g.st32(set + 0x3C, g.ld32(set + 0x3C) + 1);
                }
                // 8. each set (at its first body; not again right after itself): AssignToBins_2C1BF0 (0 gives up and
                // returns 0); then its share +0x34 = 4 when it is below the room (budget - set +0x38), else the room /
                // its contacts (+0x30), at least 1, and 4 from 3 up
                uint32_t lastSet = 0;
                for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
                {
                    const uint32_t set = find(binOf(g.ld32(g.ld32(block) + 4 * i)));
                    if (g.ld32(set + 4) != 0 || set == lastSet)
                        continue;
                    lastSet = set;
                    if (call(rdram, ctx, runtime, 0x2C1BF0u, {set}) == 0)
                    {
                        ret(ctx, 0);
                        return;
                    }
                    const uint32_t room = g.ld32(world + 0x44) - g.ld32(set + 0x38);
                    if (g.ld32(set + 0x34) < room)
                    {
                        g.st32(set + 0x34, 4);
                        continue;
                    }
                    // PS2RECOMP-QUIRK: divu by 0 (lo all ones, the dividend in HI, as PS2Recomp leaves them; then the
                    // game's break 7)
                    const uint32_t each = g.ld32(set + 0x30);
                    uint32_t share;
                    if (each == 0)
                    {
                        ctx->lo = 0xFFFFFFFFFFFFFFFFull;
                        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(room)));
                        share = 0xFFFFFFFFu;
                        runtime->handleBreak(rdram, ctx);
                    }
                    else
                    {
                        share = room / each;
                        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(share)));
                        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(room % each)));
                    }
                    g.st32(set + 0x34, share);
                    if (share == 0)
                        g.st32(set + 0x34, 1);
                    if (g.ld32(set + 0x34) >= 3)
                        g.st32(set + 0x34, 4);
                }
                // 9. each contact: points cut to its live ends' sets' shares (4 for a dead end), then to what fits the
                // sets' word room (0x154 - set +0x44; both ends in one set count twice), and its rows placed in its
                // ends' parts' slots (the sets' slot nodes +8 + 8k and room +0xC + 8k, copied to sp +0x30/+0x10 for
                // the first end's set and +0x40/+0x20 for the second): one set takes the part with the greater +0x24
                // first. Placed, the parts' +0x28 grow by the rows and the sets are reassigned (AssignToBins_2C1BF0)
                // and take the words (+0x44); not, the contact is dropped (points 0, gp-0x7558 set)
                if (contacts != 0)
                    g.st32(at(0xBC), 0xFFFFFFFCu);
                for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
                {
                    uint32_t setA = 0, setB = 0, shareA = 4, shareB = 4;
                    if (liveEnd(c, 0xB4))
                    {
                        setA = setOf(c, 0xB4);
                        shareA = g.ld32(setA + 0x34);
                    }
                    if (liveEnd(c, 0xBC))
                    {
                        setB = setOf(c, 0xBC);
                        shareB = g.ld32(setB + 0x34);
                    }
                    const uint32_t share = shareB < shareA ? shareB : shareA;
                    if (share < g.ld32(c + 0xAC))
                        g.st32(c + 0xAC, share);
                    for (uint32_t k = 0; k < 4; ++k)
                    {
                        if (setA != 0)
                        {
                            g.st32(at(0x30 + 4 * k), g.ld32(setA + 8 + 8 * k));
                            g.st32(at(0x10 + 4 * k), g.ld32(setA + 0xC + 8 * k));
                        }
                        if (setB != 0)
                        {
                            g.st32(at(0x40 + 4 * k), g.ld32(setB + 8 + 8 * k));
                            g.st32(at(0x20 + 4 * k), g.ld32(setB + 0xC + 8 * k));
                        }
                    }
                    const auto wordsFor = [&](bool twice) {
                        const uint32_t w = (3 * g.ld32(c + 0xAC) + 3) & ~3u;
                        return twice ? 2 * w : w;
                    };
                    const auto cut = [&](uint32_t points) { g.st32(c + 0xAC, points - 1); };
                    uint32_t words = wordsFor(setA == setB);
                    uint32_t partA = 0, partB = 0;
                    if (setA != 0)
                    {
                        if (g.ld32(c + 0xB4) != 0)
                            partA = part(g.ld32(c + 0xB4), g.ld16(c + 0xB8));
                        while (0x154 - g.ld32(setA + 0x44) < words)
                        {
                            cut(g.ld32(c + 0xAC));
                            words = wordsFor(setA == setB);
                        }
                    }
                    if (setB != 0)
                    {
                        if (g.ld32(c + 0xBC) != 0)
                            partB = part(g.ld32(c + 0xBC), g.ld16(c + 0xC0));
                        if (setB != setA)
                            while (0x154 - g.ld32(setB + 0x44) < words)
                            {
                                cut(g.ld32(c + 0xAC));
                                words = wordsFor(false);
                            }
                    }
                    const uint32_t quads = (3 * g.ld32(c + 0xAC) + 3) >> 2;
                    if (setA == setB)
                    {
                        if (g.ld16(partB + 0x24) < g.ld16(partA + 0x24))
                            std::swap(partA, partB);
                        if (!place(partB, at(0x30), at(0x10), quads))
                            g.st32(c + 0xAC, 0);
                        else
                        {
                            add16(partB + 0x28, quads);
                            if (place(partA, at(0x30), at(0x10), quads))
                            {
                                add16(partA + 0x28, quads);
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setA});
                            }
                            else
                            {
                                g.st32(c + 0xAC, 0);
                                add16(partB + 0x28, 0u - quads);
                            }
                        }
                    }
                    else if (setA != 0)
                    {
                        if (!place(partA, at(0x30), at(0x10), quads))
                            g.st32(c + 0xAC, 0);
                        else
                        {
                            add16(partA + 0x28, quads);
                            if (setB == 0)
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setA});
                            else if (place(partB, at(0x40), at(0x20), quads))
                            {
                                add16(partB + 0x28, quads);
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setA});
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setB});
                            }
                            else
                            {
                                g.st32(c + 0xAC, 0);
                                add16(partA + 0x28, 0u - quads);
                            }
                        }
                    }
                    else
                    {
                        if (place(partB, at(0x40), at(0x20), quads))
                        {
                            add16(partB + 0x28, quads);
                            call(rdram, ctx, runtime, 0x2C1BF0u, {setB});
                        }
                        else
                            g.st32(c + 0xAC, 0);
                    }
                    if (g.ld32(c + 0xAC) == 0)
                    {
                        if (g.ld32(gp - 0x7558) == 0)
                            g.st32(gp - 0x7558, 1);
                    }
                    else
                    {
                        if (setA != 0)
                            g.st32(setA + 0x44, g.ld32(setA + 0x44) + words);
                        if (setB != 0 && setB != setA)
                            g.st32(setB + 0x44, g.ld32(setB + 0x44) + words);
                    }
                }
                // 10. each contact's set (+0xD4): with both ends live and apart, the sets are merged (MergeBinSets_2C1CB8,
                // then AssignToBins_2C1BF0) when their words come under 0x155 and the other set's parts (its nodes from
                // +0x28) fit the lower-addressed set's free slots (copied to sp +0x58 + 8k), else the contact is split
                // off (SplitContact_2C1E10)
                for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
                {
                    mirror(9, c + 0xBC);
                    if (!(liveEnd(c, 0xB4) && liveEnd(c, 0xBC)))
                    {
                        g.st32(c + 0xD4, setOf(c, liveEnd(c, 0xB4) ? 0xB4 : 0xBC));
                        continue;
                    }
                    const uint32_t setA = setOf(c, 0xB4), setB = setOf(c, 0xBC);
                    mirror(11, setA);
                    if (setA == setB)
                    {
                        g.st32(c + 0xD4, setB);
                        continue;
                    }
                    bool fits = false;
                    if (g.ld32(setA + 0x44) + g.ld32(setB + 0x44) < 0x155)
                    {
                        const uint32_t keep = setA < setB ? setA : setB;
                        uint32_t node = g.ld32((setA < setB ? setB : setA) + 0x28);
                        uint32_t k = g.ld32(keep + 0x2C);
                        for (uint32_t i = k; i < 4; ++i)
                        {
                            g.st32(at(0x58 + 8 * i), g.ld32(keep + 8 + 8 * i));
                            g.st32(at(0x5C + 8 * i), g.ld32(keep + 0xC + 8 * i));
                        }
                        mirror(9, k < 4 ? 4 : k);
                        fits = true;
                        for (; node != 0; node = g.ld32(node))
                        {
                            const uint32_t quads = g.ld16(g.ld32(node + 8) + 0x28);
                            if (g.ld32(at(0x5C + 8 * k)) < quads)
                            {
                                if (k >= 3)
                                {
                                    fits = false;
                                    break;
                                }
                                ++k;
                            }
                            g.st32(at(0x5C + 8 * k), g.ld32(at(0x5C + 8 * k)) - quads);
                        }
                        mirror(10, k);
                    }
                    if (fits)
                    {
                        const uint32_t set = call(rdram, ctx, runtime, 0x2C1CB8u, {setA, setB});
                        call(rdram, ctx, runtime, 0x2C1BF0u, {set});
                        g.st32(c + 0xD4, set);
                    }
                    else
                        call(rdram, ctx, runtime, 0x2C1E10u, {world, block, c});
                }
                // 11. each set's bin +0x48 = its block (the root's: this block for the first, then new blocks at the
                // end of the list, world +0xC8 counting them), each block taking the bodies (its nodes' bodies, each
                // once in a row) and joints (+0x3C of them) from this block's arrays on; the joints and contacts are
                // dealt to their sets' blocks (contacts chained in front, through +0xDC from block +4)
                const uint32_t blockJoints = g.ld32(block + 0x10);
                uint32_t bodyAt = g.ld32(block), jointAt = g.ld32(block + 8);
                bool first = true;
                for (uint32_t i = 0; i < g.ld32(at(0xB4)); ++i)
                {
                    const uint32_t bin = g.ld32(at(0xA8)) + 0x4C * i;
                    const uint32_t parent = g.ld32(bin + 4);
                    if (parent != 0)
                    {
                        g.st32(bin + 0x48, g.ld32(parent + 0x48));
                        continue;
                    }
                    if (first)
                    {
                        g.st32(bin + 0x48, block);
                        first = false;
                    }
                    else
                    {
                        const uint32_t n = g.ld32(world + 0xC8);
                        g.st32(bin + 0x48, g.ld32(world + 0xD4) + 0x28 * n);
                        g.st32(world + 0xC8, n + 1);
                    }
                    const uint32_t to = g.ld32(bin + 0x48);
                    g.st32(to + 0x18, 0);
                    g.st32(to + 0xC, 0);
                    g.st32(to + 0x14, 0);
                    g.st32(to, bodyAt);
                    g.st32(to + 0x10, 0);
                    g.st32(to + 8, jointAt);
                    bodyAt += 4 * g.ld32(bin + 0x40);
                    g.st32(to + 4, 0);
                    jointAt += 4 * g.ld32(bin + 0x3C);
                    uint32_t lastBody = 0;
                    for (uint32_t n = g.ld32(bin + 0x28); n != 0; n = g.ld32(n))
                    {
                        const uint32_t body = g.ld32(n + 0xC);
                        if (body == lastBody)
                            continue;
                        lastBody = body;
                        const uint32_t into = g.ld32(bin + 0x48), count = g.ld32(into + 0xC);
                        g.st32(g.ld32(into) + 4 * count, body);
                        g.st32(into + 0xC, count + 1);
                        g.st32(into + 0x14, g.ld32(into + 0x14) + g.ld16(body + 0xC));
                    }
                }
                mirror(9, bodyAt);
                mirror(10, jointAt);
                if (g.ld32(at(0xB4)) != 0)
                    mirror(11, 0x4C);
                if (blockJoints != 0)
                {
                    const uint32_t copy = g.ld32(world + 0xF0), from = g.ld32(block + 8);
                    for (uint32_t k = 0; k < blockJoints; ++k)
                        g.st32(copy + 4 * k, g.ld32(from + 4 * k));
                    for (uint32_t k = 0; k < blockJoints; ++k)
                    {
                        const uint32_t joint = g.ld32(g.ld32(world + 0xF0) + 4 * k);
                        const uint32_t to = g.ld32(g.ld32(joint + 8) + 0x48), count = g.ld32(to + 0x10);
                        g.st32(g.ld32(to + 8) + 4 * count, joint);
                        g.st32(to + 0x10, count + 1);
                    }
                }
                for (uint32_t c = contacts; c != 0;)
                {
                    const uint32_t next = g.ld32(c + 0xDC), to = g.ld32(g.ld32(c + 0xD4) + 0x48);
                    g.st32(c + 0xDC, g.ld32(to + 4));
                    g.st32(to + 4, c);
                    c = next;
                }
            }
        }
        g.st32(at(0xC0), 0x28 * (b + 1));
        g.st32(at(0xA4), b + 1);
    }
    // 12. every block not flagged (+0x18 bit 0): its bodies' parts' +0x28 filled into 4 slots of the limit (u16 +0x20
    // .. +0x26), +0x1C = the limit times the slot plus what the slot holds, until the slots run out
    g.st32(at(0xA4), 0);
    for (uint32_t i = 0; i != g.ld32(world + 0xC8); g.st32(at(0xA4), ++i))
    {
        const uint32_t block = g.ld32(world + 0xD4) + 0x28 * i;
        if (g.ld32(block + 0x18) & 1)
            continue;
        for (uint32_t o = 0x20; o < 0x28; o += 2)
            g.st16(block + o, 0);
        g.st32(block + 0x1C, 0);
        uint32_t slot = 0;
        bool full = false;
        const uint32_t bodies = g.ld32(block), count = g.ld32(block + 0xC);
        for (uint32_t k = 0; k < count && !full; ++k)
        {
            const uint32_t body = g.ld32(bodies + 4 * k);
            const uint32_t lim = limit();
            uint32_t base = slot * lim;
            for (uint32_t r = 0; r < g.ld16(body + 0xC) && !full; ++r)
            {
                const uint32_t p = part(body, r);
                if (static_cast<int32_t>(lim) < static_cast<int32_t>(g.ld16(block + 0x20 + 2 * slot) + g.ld16(p + 0x28)))
                {
                    base += lim;
                    g.st32(block + 0x1C, base);
                    ++slot;
                }
                if (slot >= 4)
                {
                    full = true;
                    break;
                }
                add16(block + 0x20 + 2 * slot, g.ld16(p + 0x28));
                g.st32(block + 0x1C, g.ld32(block + 0x1C) + g.ld16(p + 0x28));
            }
        }
    }
    ret(ctx, world);
}
