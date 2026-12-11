// 0x305B38 AssignColors(out, list): greedy colouring. For each group (from *list, next group at +8), whose members
// (next at +4) each hold a chain of nodes (first at member->+0, next node +0x10, a used-colours mask at
// (node->+0x14)->+8): the lowest colour not in any of the group's masks is given to every node (+0x1C) and added to
// all of their masks. out->+0xC = the number of colours used (the highest + 1). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x305B38, AssignColors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    uint32_t colours = 0;
    for (uint32_t grp = g.ld32(arg(ctx, 1)); grp != 0; grp = g.ld32(grp + 8))
    {
        uint32_t used = 0;
        for (uint32_t m = grp; m != 0;)
        {
            uint32_t n = g.ld32(m);
            m = g.ld32(m + 4);
            while (n != 0)
            {
                const uint32_t mask = g.ld32(n + 0x14);
                n = g.ld32(n + 0x10);
                used |= g.ld32(mask + 8);
            }
        }
        uint32_t c = 0;
        while (used & 1)
        {
            used >>= 1;
            ++c;
        }
        if (!(c < colours))
            colours = c + 1;
        for (uint32_t m = grp; m != 0; m = g.ld32(m + 4))
        {
            uint32_t n = g.ld32(m);
            if (n == 0)
                continue;
            const uint32_t bit = 1u << (c & 31);
            g.st32(n + 0x1C, c);
            for (;;)
            {
                const uint32_t mask = g.ld32(n + 0x14);
                g.st32(mask + 8, g.ld32(mask + 8) | bit);
                n = g.ld32(n + 0x10);
                if (n == 0)
                    break;
                g.st32(n + 0x1C, c);
            }
        }
    }
    g.st32(out + 0xC, colours);
    ret(ctx, 0);
}
