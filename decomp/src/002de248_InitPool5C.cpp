// 0x2DE248 InitPool5C (): r = 0x2E09C0(0x5C, 8, 0x40, 0, t0 = 0x708040, t1 = 0x40805) (a pool); the flag at gp-0x7414 = 1
// when it worked (set before the call, cleared again on failure); returns 1, or 0 on failure
#include "decomp_d.h"

PS2X_DECOMP(0x2DE248, InitPool5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7414, 1);
    setReg(ctx, 8, 0x708040u);
    setReg(ctx, 9, 0x40805u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x5Cu, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        g.st32(gp - 0x7414, 0);
        ret(ctx, 0);
        return;
    }

    ret(ctx, 1);
}
