// 0x2DE298 Shutdown2DE298 (): runs 0x2E4018(0, 0, 0x2DE3A0, 0, 1) (t0 = 1), then 0x2E0B40(0x708040), and clears gp-0x7414; returns
// the last call's v0
#include "decomp_d.h"

PS2X_DECOMP(0x2DE298, Shutdown2DE298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 8, 1);
    jal(rdram, ctx, runtime, 0x2E4018u, {0u, 0u, 0x2DE3A0u, 0u});
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x708040u});
    g.st32(reg(ctx, 28) - 0x7414, 0);
    ret(ctx, r);
}
