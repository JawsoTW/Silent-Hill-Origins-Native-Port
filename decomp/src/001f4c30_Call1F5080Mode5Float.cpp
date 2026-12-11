// 0x1F4C30 Call1F5080Mode5Float(a, b, v f12): 0x1F5080(a, b, 5, &v, -1) with v on the stack (0x20-byte frame,
// return address at +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4C30, Call1F5080Mode5Float, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    setReg(ctx, 6, 5);
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
