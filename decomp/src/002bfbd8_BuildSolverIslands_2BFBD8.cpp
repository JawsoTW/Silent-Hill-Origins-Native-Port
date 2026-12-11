// 0x2BFBD8 BuildSolverIslands_2BFBD8(islands, out, states, a3 unused, extraBodies, extraCount): copies the
// islands (islands +4 of them from +8, 0x28 bytes each) into the solver's block list out: out +4 = the block
// count, blocks from out +0x10 (0x28 each). Each block gets its bodies (island +4 of them in a list from +8: node
// +8 next, +0xC body) appended to the shared body array out +8 (block +0 points at its part, +0xC the count, +0x14
// the sum of the bodies' u16 +0xC), its joints (island +0x10 of them, list from +0x14 linking at joint +8)
// appended to out +0xC (block +8, +0x10 the count), and its contacts (island +0x1C, list from +0x20 linking at
// contact +0xD4) chained through contact +0xDC from block +4; +0x18 = 0. Then each extra body whose state (states
// + 16 x its u16 +0x20) is already set gets the state cleared; one that is not, and whose bit is set in its
// owner's mask (body +0x24 -> +0x60), gets a block of its own with just itself (its joints array part and contacts
// left alone). v0 is 0 when any loop ran.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2BFBD8, BuildSolverIslands_2BFBD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t islands = arg(ctx, 0), out = arg(ctx, 1), states = arg(ctx, 2);
    const uint32_t extraBodies = arg(ctx, 4), extraCount = arg(ctx, 5);
    const uint32_t islandCount = g.ld32(islands + 4);
    const uint32_t blocks = g.ld32(out + 0x10);
    uint32_t bodiesUsed = 0, jointsUsed = 0, blockCount = 0;
    for (uint32_t i = 0; i < islandCount; ++i)
    {
        const uint32_t island = islands + 8 + 0x28 * i, block = blocks + 0x28 * i;
        const uint32_t bodyCount = g.ld32(island + 4), jointCount = g.ld32(island + 0x10);
        const uint32_t contactCount = g.ld32(island + 0x1C);
        // the bodies, and the sum of their row counts
        const uint32_t bodyPart = g.ld32(out + 8) + 4 * bodiesUsed;
        g.st32(block, bodyPart);
        uint32_t rows = 0, node = g.ld32(island + 8);
        for (uint32_t k = 0; k < bodyCount; ++k)
        {
            const uint32_t body = g.ld32(node + 0xC);
            node = g.ld32(node + 8);
            g.st32(bodyPart + 4 * k, body);
            rows += g.ld16(body + 0xC);
        }
        bodiesUsed += bodyCount;
        g.st32(block + 0x14, rows);
        g.st32(block + 0xC, bodyCount);
        // the joints
        const uint32_t jointPart = g.ld32(out + 0xC) + 4 * jointsUsed;
        g.st32(block + 8, jointPart);
        uint32_t link = g.ld32(island + 0x14);
        for (uint32_t k = 0; k < jointCount; ++k)
        {
            g.st32(jointPart + 4 * k, link - 8);
            link = g.ld32(link);
        }
        g.st32(block + 0x10, jointCount);
        jointsUsed += jointCount;
        // the contacts, chained through +0xDC
        link = g.ld32(island + 0x20);
        g.st32(block + 4, 0);
        uint32_t last = 0;
        for (uint32_t k = 0; k < contactCount; ++k)
        {
            const uint32_t contact = link - 0xD4;
            g.st32(k == 0 ? block + 4 : last + 0xDC, contact);
            last = contact;
            link = g.ld32(link);
        }
        if (last != 0)
            g.st32(last + 0xDC, 0);
        g.st32(block + 0x18, 0);
        blockCount = i + 1;
    }
    g.st32(out + 4, blockCount);
    if (islandCount != 0)
        setReg(ctx, 2, 0);
    // bodies outside the islands: each enabled one not yet handled gets a block of its own
    blockCount = islandCount;
    for (uint32_t k = 0; k < extraCount; ++k)
    {
        const uint32_t body = g.ld32(extraBodies + 4 * k);
        const uint32_t id = g.ld16(body + 0x20), state = states + 16 * id;
        if (g.ld32(state) != 0)
        {
            g.st32(state, 0);
            continue;
        }
        if (!(g.ld32(g.ld32(g.ld32(body + 0x24) + 0x60) + 4 * (id >> 5)) & (1u << (id & 31))))
            continue;
        const uint32_t slot = g.ld32(out + 8) + 4 * bodiesUsed, block = g.ld32(out + 0x10) + 0x28 * blockCount;
        g.st32(slot, body);
        g.st32(block + 0xC, 1);
        g.st32(block + 0x14, g.ld16(body + 0xC));
        g.st32(block + 0x18, 0);
        g.st32(block, slot);
        g.st32(block + 0x10, 0);
        g.st32(block + 4, 0);
        ++blockCount;
        ++bodiesUsed;
    }
    if (extraCount != 0)
        setReg(ctx, 2, 0);
    g.st32(out + 4, blockCount);
    retVoid(ctx);
}
