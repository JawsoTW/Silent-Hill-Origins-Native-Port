// 0x1DBEA8 Call255168Float_1DBFF0(a, v f12): when a is not 0, 0x255168(a, 0x1DBFF0, &v) with v on the stack.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DBEA8, Call255168Float_1DBFF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 6, f.at(0));
        setReg(ctx, 5, 0x1DBFF0u);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
