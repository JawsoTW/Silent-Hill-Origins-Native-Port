// 0x201820 Release_5C0168(h, now): looks for h in the list at (word at 0x5C0168) (linked by +0); when found, its
// count (+0x20) goes down unless it is 0, and with now not 0, 0x201890(&cursor) runs (the cursor, holding h, is
// on the stack: 0x20-byte frame, return address at +0x10). Returns count - 1 when found without now, 0 when not
// found, 0x5C0000 for an empty list, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201820, Release_5C0168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint64_t h = reg64(ctx, 4);
    uint32_t node = g.ld32(0x5C0168u);
    g.st32(f.at(0), node);
    if (node == 0)
    {
        ret(ctx, 0x5C0000u);
        return;
    }
    setReg(ctx, 6, 1);
    while (true)
    {
        node = g.ld32(f.at(0));
        if (sext(node) == h)
        {
            const uint32_t count = g.ld32(node + 0x20u);
            if (count != 0)
                g.st32(node + 0x20u, count - 1u);
            if (reg64(ctx, 5) == 0)
            {
                ret(ctx, count - 1u);
                return;
            }
            setReg(ctx, 4, f.at(0));
            call(rdram, ctx, runtime, 0x201890u);
            retVoid(ctx);
            return;
        }
        const uint32_t next = g.ld32(node);
        g.st32(f.at(0), next);
        if (next == 0)
            break;
    }
    ret(ctx, 0);
}
