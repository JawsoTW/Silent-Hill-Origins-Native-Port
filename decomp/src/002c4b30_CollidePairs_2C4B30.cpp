// 0x2C4B30 CollidePairs_2C4B30(world, pairs, pairCount, contacts, maxContacts): runs the VU0 collision over the
// candidate pairs (0x14 bytes each: +0 object A, +4 u16 index A, +8 object B, +0xC u16 index B, +0x10 the pair's
// data) and writes at most maxContacts contacts (0xE0 bytes each). The collider state is world +0x37C; the space
// is *(world +0x70), and its tables give a word and a float (+0xC014/+0xC018 from its +0) kept for the run. For
// each pair: both ends' frames go to sp+0 / sp+0x20 (IfBitSetCall2B7C48_2AD2E0 for an indexed end,
// DrawWithTransform_2A9CC0 otherwise); 0x2C5C88 gathers each end's shapes (A against B, then B against A when A
// had any), 0x2C6138 tests them, and each hit it reports (8 bytes from the state's +0) goes through 0x2C6388. When
// the state's overflow flag (+0x78) is set, the batch stops (before the pair's hits when it was not the batch's
// first pair, which is then retried). Then the batch's contact groups (state +0x30 of them at +0x2C, 0x120 bytes
// each) are turned into contacts by 0x2C7CF0, consecutive groups for the same two ends (+0x58/+0x5C and
// +0xD8/+0xDC: same object and index, or both indices 0xFFFF) together. Returns the number of contacts made.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C4B30, CollidePairs_2C4B30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), pairs = arg(ctx, 1), pairCount = arg(ctx, 2);
    const uint32_t contacts = arg(ctx, 3), maxContacts = arg(ctx, 4);
    const Frame frame(ctx, 0x110);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.st32(at(0x44), pairCount);
    g.st32(at(0x40), pairs);
    g.st32(at(0x48), contacts);
    g.st32(at(0x4C), maxContacts);
    if (pairCount == 0 || maxContacts == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t state = world + 0x37C;
    const uint32_t space = g.ld32(g.ld32(world + 0x70));
    g.st32(at(0x54), 0);
    g.st32(at(0x58), space);
    const uint32_t tables = g.ld32(space) + 0x8000;
    g.st32(at(0x5C), g.ld32(tables + 0x4018));
    g.st32(state + 0x70, g.ld32(tables + 0x4014));
    g.st32(state + 0x74, g.ld32(g.ld32(at(0x58)) + 0xC));
    call(rdram, ctx, runtime, 0x2D4778u, {world});
    // (the game checks pairCount and maxContacts again here)
    g.st32(at(0x60), 0); // the pair index, also at +0x54, and its offsets at +0x64 / +0x68
    g.st32(at(0x64), 0);
    g.st32(at(0x68), 8);
    g.st32(state + 0x30, 0);
    const uint32_t endA = at(0), endB = at(0x20);
    // two contact groups belong together when both ends match: the same object and index, or both indices 0xFFFF
    auto sameEnd = [&](uint32_t f, uint32_t h) {
        const uint32_t indexF = g.ld16(f + 4), indexH = g.ld16(h + 4);
        if (indexF == 0xFFFF && indexH == 0xFFFF)
            return true;
        return g.ld32(f) == g.ld32(h) && indexF == indexH;
    };
    uint32_t made = 0;
    for (;;)
    {
        g.st32(at(0x50), g.ld32(at(0x60)));
        g.st32(state + 0x3C, 0);
        g.st32(state + 0x78, 0);
        uint32_t i = g.ld32(at(0x54));
        while (i < pairCount)
        {
            const uint32_t pair = pairs + 0x14 * i;
            if (g.ld16(pair + 4) != 0xFFFF)
                call(rdram, ctx, runtime, 0x2AD2E0u, {g.ld32(at(0x58)), g.ld32(pair), endA});
            else
                call(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(pair), 0, 0, endA});
            if (g.ld16(pair + 0xC) != 0xFFFF)
                call(rdram, ctx, runtime, 0x2AD2E0u, {g.ld32(at(0x58)), g.ld32(pair + 8), endB});
            else
                call(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(pair + 8), 0, 0, endB});
            g.st32(state + 0x04, 0);
            g.st32(state + 0x1C, 0);
            g.st32(state + 0x10, 0);
            g.st32(state + 0x5C, 0);
            call(rdram, ctx, runtime, 0x2C5C88u, {state, pair, 0, endA, endB, pair + 8});
            const uint32_t shapesA = reg(ctx, 2);
            uint32_t shapesB = 0;
            if (shapesA != 0)
            {
                call(rdram, ctx, runtime, 0x2C5C88u, {state, pair + 8, 0, endB, endA, pair});
                shapesB = reg(ctx, 2);
            }
            if (shapesB != 0)
            {
                call(rdram, ctx, runtime, 0x2C6138u, {state, shapesA, shapesB, g.ld32(pair + 0x10), g.ld32(at(0x5C))});
                const uint32_t hits = reg(ctx, 2);
                if (g.ld32(state + 0x78) != 0 && g.ld32(at(0x50)) < g.ld32(at(0x54)))
                    break; // full: this pair is done again after the batch
                for (uint32_t k = 0; k < hits; ++k)
                {
                    ctx->f[12] = g.ldf(state + 0x70);
                    call(rdram, ctx, runtime, 0x2C6388u, {state, world, g.ld32(state) + 8 * k});
                }
            }
            ++i;
            g.st32(at(0x60), g.ld32(at(0x60)) + 1);
            g.st32(at(0x64), g.ld32(at(0x64)) + 0x14);
            g.st32(at(0x54), i);
            g.st32(at(0x68), g.ld32(at(0x68)) + 0x14);
            if (i >= pairCount || g.ld32(state + 0x78) != 0)
                break;
        }
        const bool morePairs = i < pairCount;
        // the batch's contact groups
        uint32_t done = 0, group = g.ld32(state + 0x2C);
        if (g.ld32(state + 0x30) != 0 && made < maxContacts)
        {
            do
            {
                const uint32_t left = g.ld32(state + 0x30) - done;
                uint32_t run = 1;
                if (run < left)
                {
                    setReg(ctx, 11, g.ld16(group + 0x5C)); // (t3 as the game leaves it)
                    while (run < left && sameEnd(group + 0x58, group + 0x120 * run + 0x58) &&
                           sameEnd(group + 0xD8, group + 0x120 * run + 0xD8))
                        ++run;
                }
                call(rdram, ctx, runtime, 0x2C7CF0u, {state, group, run, contacts + made * 0xE0, maxContacts - made});
                done += run;
                group += run * 0x120;
                made += reg(ctx, 2);
            } while (done < g.ld32(state + 0x30) && made < maxContacts);
        }
        if (!morePairs || made >= maxContacts)
            break;
        g.st32(state + 0x30, 0);
    }
    ret(ctx, made);
}
