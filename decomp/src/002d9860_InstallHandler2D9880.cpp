// 0x2D9860 InstallHandler2D9880 (): stores 0x2D9880 (a handler) at 0x6840A8 and 1 at gp-0x74B4; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D9860, InstallHandler2D9880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6840A8u, 0x2D9880u);
    g.st32(reg(ctx, 28) - 0x74B4, 1);
    ret(ctx, 1);
}
