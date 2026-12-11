// 0x1BE7A8 Call1FF460_6B43C8(out): *out = 0; h = word at 0x6B43C8; unless h is the word at 0x701A70 or *h is 0,
// 0x1FF460(&{h, 0}) with the pair on the stack (0x20-byte frame, the return address at +0x10). v0 is left as
// 0x6B0000 or *h when nothing is called, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE7A8, Call1FF460_6B43C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(arg(ctx, 0), 0);
    const uint32_t h = g.ld32(0x6B43C8u);
    if (h == g.ld32(0x701A70u))
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    setReg(ctx, 5, h);
    const uint32_t first = g.ld32(h);
    setReg(ctx, 4, f.at(0));
    if (first == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), h);
    g.st32(f.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
