// 0x2DF4B8 InitPool10 (): r = 0x2E09C0(0x10, 8, 0x40, 0, t0 = 0x708090, t1 = 0x40802) (a pool); the flag at gp-0x7408 = 1
// when it worked; returns 1, or 0 on failure
#include "decomp_d.h"

PS2X_DECOMP(0x2DF4B8, InitPool10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);

    setReg(ctx, 8, 0x708090u);
    setReg(ctx, 9, 0x40802u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x10u, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {

        ret(ctx, 0);
        return;
    }
    g.st32(gp - 0x7408, 1);
    ret(ctx, 1);
}
