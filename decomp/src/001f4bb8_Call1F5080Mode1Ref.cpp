// 0x1F4BB8 Call1F5080Mode1Ref(a, b, c): 0x1F5080(a, b, 1, &c, -1) with c on the stack (0x20-byte frame, the return
// address saved at +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4BB8, Call1F5080Mode1Ref, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st32(f.at(0), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 6, 1);
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
