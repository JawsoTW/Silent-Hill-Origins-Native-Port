// 0x256090 SetFB8IncFBC(a0, v): 0x6B3FB8 = v and 0x6B3FBC += 1; returns a0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256090, SetFB8IncFBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3FBCu);
    g.st32(0x6B3FB8u, arg(ctx, 1));
    setReg(ctx, 3, n + 1u);
    g.st32(0x6B3FBCu, n + 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
