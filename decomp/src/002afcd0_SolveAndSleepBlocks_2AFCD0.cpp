// 0x2AFCD0 SolveAndSleepBlocks_2AFCD0(world): starts the row list (world +0xD8: count 0, +0 from world +0x7C)
// and runs BuildAndSolve_2C01C0 (world +0xC4, the list, +0xDC, +0xE0, +0x74, +0x78, +0xB4, +0xB8; stack +0x8C,
// +0x90). Then each block (world +0xD4, +0xC8 of them, 0x28 each) is woken (+0x18 bit 0 cleared) and put back to
// sleep (bit 0 set) unless one of its bodies (+0 / +0xC), one end of its contacts (+4, chained through +0xDC; ends
// +0xB4 / +0xBC, ids +0xB8 / +0xC0, 0xFFFF none) or of its joints (+8 / +0x10; ends +0x50 / +0x58, ids +0x54 /
// +0x5C) is a live body: its owner (+0x24) has its bit (u16 +0x20) set in the mask at owner +0x5C. Returns world.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AFCD0, SolveAndSleepBlocks_2AFCD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const uint64_t world64 = reg64(ctx, 4);
    const Frame frame(ctx, 0x40);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    const uint32_t list = g.ld32(world + 0xD8);
    g.st32(list + 4, 0);
    g.st32(list, g.ld32(world + 0x7C));
    g.st32(at(0), g.ld32(world + 0x8C));
    g.st32(at(8), g.ld32(world + 0x90));
    auto w = [&](uint32_t o) { return g.ld32(world + o); };
    call(rdram, ctx, runtime, 0x2C01C0u, {world + 0xC4, list, w(0xDC), w(0xE0), w(0x74), w(0x78), w(0xB4), w(0xB8)});
    // a body is live when its owner's mask (+0x5C) has its bit (u16 +0x20)
    auto live = [&](uint32_t body) {
        const uint32_t owner = g.ld32(body + 0x24);
        if (owner == 0)
            return false;
        const uint32_t id = g.ld16(body + 0x20);
        return (g.ld32(g.ld32(owner + 0x5C) + 4 * (id >> 5)) & (1u << (id & 0x1F))) != 0;
    };
    // an end (body at +o, its id at +o + 4) that is there and live
    auto liveEnd = [&](uint32_t obj, uint32_t o) { return g.ld16(obj + o + 4) != 0xFFFF && live(g.ld32(obj + o)); };
    if (g.ld32(world + 0xC8) != 0)
    {
        const uint32_t blocks = g.ld32(world + 0xD4);
        mult(0, 0x28);
        for (uint32_t i = 0; i < g.ld32(world + 0xC8);)
        {
            const uint32_t block = blocks + 0x28 * i;
            g.st32(block + 0x18, g.ld32(block + 0x18) & 0xFFFFFFFEu);
            bool awake = false;
            if (g.ld32(block + 0xC) != 0)
            {
                mult(i, 0x28);
                const uint32_t bodies = g.ld32(block);
                for (uint32_t k = 0; k < g.ld32(block + 0xC) && !awake; ++k)
                    awake = live(g.ld32(bodies + 4 * k));
            }
            if (!awake)
            {
                mult(i, 0x28);
                for (uint32_t c = g.ld32(block + 4); c != 0 && !awake; c = g.ld32(c + 0xDC))
                {
                    const bool second = g.ld16(c + 0xC0) != 0xFFFF; // (read first, as the game does)
                    awake = liveEnd(c, 0xB4) || (second && live(g.ld32(c + 0xBC)));
                }
            }
            if (!awake)
            {
                mult(i, 0x28);
                if (g.ld32(block + 0x10) != 0)
                {
                    mult(i, 0x28);
                    for (uint32_t k = 0; k < g.ld32(block + 0x10) && !awake; ++k)
                    {
                        const uint32_t joint = g.ld32(g.ld32(block + 8) + 4 * k);
                        const bool second = g.ld16(joint + 0x5C) != 0xFFFF;
                        awake = liveEnd(joint, 0x50) || (second && live(g.ld32(joint + 0x58)));
                    }
                }
                if (!awake)
                {
                    mult(i, 0x28);
                    g.st32(block + 0x18, g.ld32(block + 0x18) | 1);
                }
            }
            ++i;
            mult(i, 0x28);
        }
    }
    setReg64(ctx, 2, world64);
    retVoid(ctx);
}
