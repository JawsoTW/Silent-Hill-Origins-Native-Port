// 0x16A060 VarArgsStub16A060(a, ...): an empty varargs function: stores a1-t3 and f12/f14/f16/f18 to its frame as gcc
// does, and returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16A060, VarArgsStub16A060, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x80;
    for (int r = 5; r <= 11; ++r)
        g.st64(sp + 0x48 + (r - 5) * 8, reg64(ctx, r));
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0x38 + i * 4, ctx->f[12 + 2 * i]);
    setReg(ctx, 29, sp + 0x80);
    retVoid(ctx);
}
