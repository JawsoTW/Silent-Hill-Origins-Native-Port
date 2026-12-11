// 0x1F88D8 FindTightestRange(x, table): table of {lo, hi, value} ending with lo = -1; among the entries with
// lo <= x < hi (unsigned; x the whole register) keeps the first one, replacing it by a later one that lies inside it
// (hi <= best.hi and best.lo <= lo); once one is found, stops at the first entry with x < lo. Returns its value, or 0
// (also for a null table).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F88D8, FindTightestRange, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tbl = arg(ctx, 1);
    const uint64_t x = reg64(ctx, 4);
    if (reg64(ctx, 5) == 0)
        return ret(ctx, 0);
    int32_t best = -1;
    if (g.ld32(tbl) != 0xFFFFFFFFu)
    {
        uint32_t p = tbl;
        int32_t idx = 0;
        for (;;)
        {
            const uint32_t lo = g.ld32(p);
            bool tail = true;
            if (!(x < sext(lo)))
            {
                const uint32_t hi = g.ld32(p + 4u);
                if (x < sext(hi))
                {
                    tail = false;
                    if (best == -1)
                        best = idx;
                    else
                    {
                        const uint32_t b = static_cast<uint32_t>(best) * 12u + tbl;
                        if (!(g.ld32(b + 4u) < hi) && !(lo < g.ld32(b)))
                            best = idx;
                    }
                }
            }
            if (tail && best >= 0 && x < sext(g.ld32(p)))
                break;
            p += 12u;
            ++idx;
            if (g.ld32(p) == 0xFFFFFFFFu)
                break;
        }
    }
    if (best == -1)
        return ret(ctx, 0);
    ret(ctx, g.ld32(static_cast<uint32_t>(best) * 12u + tbl + 8u));
}
