// 0x2E3FA0 RunAllUntilFail2E3FA0 (fns, count): calls fns[0 .. count-1] in turn with no arguments set; returns 0 as soon as one returns
// 0, else 1 (the same code as 0x2DB068)
#include "decomp_d.h"

PS2X_DECOMP(0x2E3FA0, RunAllUntilFail2E3FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fns = arg(ctx, 0), count = arg(ctx, 1);
    for (uint32_t i = 0; i < count; ++i)
    {
        // each function gets the registers as they are (a0 = the list only for the first one)
        if (jal(rdram, ctx, runtime, g.ld32(fns + i * 4)) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
