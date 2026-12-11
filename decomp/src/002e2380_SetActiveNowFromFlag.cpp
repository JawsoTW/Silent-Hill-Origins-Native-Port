// 0x2E2380 SetActiveNowFromFlag (obj, unused, &on): as SetActiveNow (0x2E1E70) with on read from memory; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E2380, SetActiveNowFromFlag, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(arg(ctx, 2)) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 0u});
        g.st32(obj + 0x6C, g.ld32(reg(ctx, 28) - 0x73DC));
    }
    else
        jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 1u});
    ret(ctx, obj);
}
