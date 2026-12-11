// 0x1DE278 InitAllModules(): calls 0x1DFF68, 0x1DDB00, 0x1E0498, 0x1DFA78, 0x1DCFE0, 0x1DF690 and 0x1DD7A0 in order,
// stopping at the first one that returns 0; returns 1 if all of them worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE278, InitAllModules, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t steps[7] = {0x1DFF68u, 0x1DDB00u, 0x1E0498u, 0x1DFA78u, 0x1DCFE0u, 0x1DF690u, 0x1DD7A0u};
    for (const uint32_t step : steps)
    {
        call(rdram, ctx, runtime, step);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
