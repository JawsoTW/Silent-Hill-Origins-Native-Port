// 0x2DE2E0 RunAllUntilFail (fns, n): calls the n functions in the table fns in order (registers passed through); returns 0 as soon as one
// returns 0, else 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DE2E0, RunAllUntilFail, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n = reg64(ctx, 5);
    if (n == 0)
    {
        ret(ctx, 1);
        return;
    }
    uint32_t table = arg(ctx, 0);
    for (uint64_t i = 0;;)
    {
        jal(rdram, ctx, runtime, g.ld32(table));
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        ++i;
        table += 4;
        if (!(i < n))
            break;
    }
    ret(ctx, 1);
}
