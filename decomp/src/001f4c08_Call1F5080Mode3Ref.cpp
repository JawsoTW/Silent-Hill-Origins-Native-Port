// 0x1F4C08 Call1F5080Mode3Ref(a, b, c): 0x1F5080(a, b, 3, &c, -1) (as 0x1F4BB8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4C08, Call1F5080Mode3Ref, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st32(f.at(0), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 6, 3);
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
