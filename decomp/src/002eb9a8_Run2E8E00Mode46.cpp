// 0x2EB9A8 Run2E8E00Mode46 (x): r = 0x321210(x), then 0x2E8E00(0, 0, 0, 0x46, t0 = 0, t1 = r,
// t2 = x, t3 = 0) and 0x321240(); returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x2EB9A8, Run2E8E00Mode46, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t x = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 8, 0);
    setReg64(ctx, 9, r);
    setReg64(ctx, 10, x);
    setReg64(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {0u, 0u, 0u, 0x46u});
    jal(rdram, ctx, runtime, 0x321240u);
    retVoid(ctx);
}
