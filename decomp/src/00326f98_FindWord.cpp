// 0x326F98 FindWord (p, end, value): the first word from p on that equals value (whole registers compared, as the game does), checking
// p before testing p < end each time; returns its address when it is still below end, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x326F98, FindWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t p = reg64(ctx, 4);
    const uint64_t end = reg64(ctx, 5), value = reg64(ctx, 6);
    for (;;)
    {
        const bool found = sext(g.ld32(static_cast<uint32_t>(p))) == value;
        const bool inside = p < end;
        if (found || !inside)
        {
            setReg64(ctx, 2, found && inside ? p : 0);
            retVoid(ctx);
            return;
        }
        p = sext(static_cast<uint32_t>(p) + 4);
    }
}
