// 0x259070 CompareDrawItems(pa, pb): a sort comparison of the items *pa and *pb. Items with the same +8 record
// compare equal (0). Otherwise each item scores 0x10 when its record (+8, not 0) has +7 not 0xFF or, with a first
// word, a type (byte +0x23 of that word's first word, as (byte << 8) & 0xF00) of 0x100, 0x300 or 0x500; then the
// halves +0x10, +0x12, +0xE and +0xC are compared in turn, the larger one adding 8, 4, 2 and 1 to its item's score.
// Returns a's score minus b's. Leaf, no frame.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x259070, CompareDrawItems, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pa = reg(ctx, 4), pb = reg(ctx, 5);
    const uint32_t recA = g.ld32(g.ld32(pa) + 8u), recB = g.ld32(g.ld32(pb) + 8u);
    if (recA == recB)
        return ret(ctx, 0);
    const auto score = [&](uint32_t rec) -> uint32_t {
        if (rec == 0)
            return 0;
        bool high = false;
        const uint32_t first = g.ld32(rec);
        if (first != 0)
        {
            const uint32_t type = (g.ld8(g.ld32(first) + 0x23u) << 8) & 0xF00u;
            high = type == 0x100u || type == 0x300u || type == 0x500u;
        }
        if (g.ld8(rec + 7u) != 0xFFu)
            high = true;
        return high ? 0x10u : 0u;
    };
    uint32_t a = score(recA), b = score(recB);
    const uint32_t itemA = g.ld32(pa), itemB = g.ld32(pb);
    const uint32_t offsets[4] = {0x10u, 0x12u, 0xEu, 0xCu}, bits[4] = {8u, 4u, 2u, 1u};
    for (int i = 0; i < 4; ++i)
    {
        const uint32_t ha = g.ld16(itemA + offsets[i]), hb = g.ld16(itemB + offsets[i]);
        if (ha < hb)
            b |= bits[i];
        if (hb < ha)
            a |= bits[i];
    }
    ret(ctx, a - b);
}
