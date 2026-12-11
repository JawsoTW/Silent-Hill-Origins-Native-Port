// 0x281620 SetTextureSamplingBits(object): for the object's sampling record (its plugin slot at the offset in
// gp-0x77E8; the first 0x40-byte half when the record's mode +0x80 is 4, else the second), maps the two settings at
// +4 and +8 (1..8, jump tables 0x6ACCE0 / 0x6ACD00 in the game) to 0..5 and stores the matching byte of the table
// 0x67E6A0[second][first] with bit 39 set into the half's +0x28 (64 bits); returns that value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281620, SetTextureSamplingBits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const uint32_t record = g.ld32(object + g.ld32(reg(ctx, 28) - 0x77E8u));
    const uint32_t half = record + (g.ld32(record + 0x80u) != 4 ? 0x40u : 0u);
    // setting 1..8 -> index (the game's two jump tables are the same): 1->0 2->1 5->2 6->3 7->4, 3, 4, 8 and others->5
    auto index = [](uint32_t setting) -> uint32_t
    {
        switch (setting)
        {
        case 1: return 0;
        case 2: return 1;
        case 5: return 2;
        case 6: return 3;
        case 7: return 4;
        default: return 5;
        }
    };
    const uint32_t first = index(g.ld32(half + 4u)), second = index(g.ld32(half + 8u));
    const uint64_t value = g.ld8(0x67E6A0u + second * 6u + first) | (1ull << 39);
    g.st64(half + 0x28u, value);
    setReg64(ctx, 2, value);
    ctx->pc = reg(ctx, 31);
}
