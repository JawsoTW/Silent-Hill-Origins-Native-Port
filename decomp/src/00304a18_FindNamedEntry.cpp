// 0x304A18 FindNamedEntry (table, key, after, &index): searches the table's entries (count +4, 0x28-byte entries from +8; each starts with a
// pointer to its name pointer) for one the compare hook (0x730FC8+0xE8; 0 = equal) matches with key, starting after the
// entry `after` when given; returns the entry and sets *index to its number (when index is given), else 0 and -1
#include "decomp_d.h"

PS2X_DECOMP(0x304A18, FindNamedEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), index = arg(ctx, 3);
    const uint64_t key = reg64(ctx, 5), after = reg64(ctx, 6), indexPtr = reg64(ctx, 7);
    if (reg64(ctx, 4) != 0 && key != 0 && g.ld32(table + 4) != 0)
    {
        uint32_t e = g.ld32(table + 8);
        int32_t left = static_cast<int32_t>(g.ld32(table + 4));
        if (after != 0)
        {
            // step past `after` (the count runs one further, as in the game)
            const bool first = sext(e) == after;
            e += 0x28;
            if (!first && left > 0)
            {
                for (;;)
                {
                    const bool hit = sext(e) == after;
                    left--;
                    if (hit || left <= 0)
                        break;
                    e += 0x28;
                }
                e += 0x28;
            }
            left--;
        }
        for (; left > 0; e += 0x28)
        {
            const uint32_t name = g.ld32(e);
            if (name != 0)
            {
                setReg(ctx, 4, g.ld32(name));
                setReg64(ctx, 5, key);
                jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0xE8));
                if (reg64(ctx, 2) == 0)
                {
                    if (indexPtr != 0)
                        g.st32(index, g.ld32(table + 4) - left);
                    ret(ctx, e);
                    return;
                }
            }
            left--;
        }
    }
    if (indexPtr != 0)
        g.st32(index, 0xFFFFFFFFu);
    ret(ctx, 0);
}
