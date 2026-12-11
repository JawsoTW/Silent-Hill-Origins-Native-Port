// 0x24CE00 SpliceCurrentLists(): r = 0x730FC8 + the offset at 0x6B4198 (the current record, see 0x24A068); a =
// r->+0x20 and b = r->+0x24 are ring lists (next +0, prev +4). Unless a is empty, all of a's nodes are moved to the
// end of b and a is made empty (an empty b is handled on its own). Then the two are swapped: r->+0x24 = a,
// r->+0x20 = b, r->+8 = 0, and r is returned. Quirk of the original: when a is empty, the record used for the swap is
// 0x730FC8 + the word at gp-0x6ED8 instead.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24CE00, SpliceCurrentLists, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = g.ld32(0x6B4198u) + 0x730FC8u;
    const uint32_t a = g.ld32(r + 0x20), b = g.ld32(r + 0x24);
    const uint32_t first = g.ld32(a);
    const uint32_t gpOff = g.ld32(reg(ctx, 28) - 0x6ED8u);
    uint32_t rec;
    if (first == a)
        rec = gpOff + 0x730FC8u;
    else
    {
        if (g.ld32(b) != b)
        {
            const uint32_t last = g.ld32(b + 4);
            g.st32(last, first);
            g.st32(first + 4, last);
            const uint32_t aLast = g.ld32(a + 4);
            g.st32(aLast, b);
            g.st32(b + 4, aLast);
        }
        else
        {
            g.st32(b, first);
            g.st32(first + 4, b);
            const uint32_t aLast = g.ld32(a + 4);
            g.st32(b + 4, aLast);
            g.st32(aLast, b);
        }
        g.st32(a, a);
        g.st32(a + 4, a);
        rec = g.ld32(0x6B4198u) + 0x730FC8u;
    }
    g.st32(rec + 0x24, a);
    g.st32(rec + 0x20, b);
    g.st32(rec + 8, 0);
    ret(ctx, rec);
}
