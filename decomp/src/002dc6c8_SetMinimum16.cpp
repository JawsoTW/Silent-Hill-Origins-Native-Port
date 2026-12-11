// 0x2DC6C8 SetMinimum16 (n): stores max(n, 16) (unsigned) at gp-0x6FE8 and returns it
#include "decomp_d.h"

PS2X_DECOMP(0x2DC6C8, SetMinimum16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0) < 0x10 ? 0x10u : arg(ctx, 0);
    g.st32(reg(ctx, 28) - 0x6FE8, n);
    ret(ctx, n);
}
