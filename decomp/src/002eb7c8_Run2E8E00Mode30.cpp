// 0x2EB7C8 Run2E8E00Mode30 (x): keeps x in the word at gp-0x7354, r = 0x321210(), then 0x2E8E00(0, 0, 0, 0x30, t0 = 0, t1 = r,
// t2 = x, t3 = 0) and 0x321240(); returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x2EB7C8, Run2E8E00Mode30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x7354, arg(ctx, 0));
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 8, 0);
    setReg64(ctx, 9, r);
    setReg64(ctx, 10, sext(g.ld32(reg(ctx, 28) - 0x7354)));
    setReg64(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {0u, 0u, 0u, 0x30u});
    jal(rdram, ctx, runtime, 0x321240u);
    retVoid(ctx);
}
