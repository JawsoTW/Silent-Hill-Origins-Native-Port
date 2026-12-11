// 0x2EFEF0 ReleaseShared6F54 (x): takes one off the count at gp-0x7334, 0x2EE858(0x686290), then 0x24C418(the object at gp-0x6F54)
// and clears it when it is set; returns x
#include "decomp_d.h"

PS2X_DECOMP(0x2EFEF0, ReleaseShared6F54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint64_t x = reg64(ctx, 4);
    g.st32(gp - 0x7334, g.ld32(gp - 0x7334) - 1);
    jal(rdram, ctx, runtime, 0x2EE858u, {0x686290u});
    const uint32_t shared = g.ld32(gp - 0x6F54);
    if (shared != 0)
    {
        jal(rdram, ctx, runtime, 0x24C418u, {shared});
        g.st32(gp - 0x6F54, 0);
    }
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
