// 0x1BCA28 CountDown2C_1FF460(obj): the counter at obj+0x2C goes down by 1; when it drops below 0 it is set to 0 and
// the handle at 0x6B43B0 is used, otherwise the one at 0x6B4390: unless the handle is the word at 0x701A70 or its
// first word is 0, 0x1FF460(&{handle, 0}) (the pair on the stack: 0x20-byte frame, return address at +0x10). v0 is
// left as 0x6B0000 or 0 when nothing is called, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BCA28, CountDown2C_1FF460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x2Cu)) - 1;
    g.st32(obj + 0x2Cu, static_cast<uint32_t>(count));
    uint32_t handleAt = 0x6B4390u;
    if (count < 0)
    {
        g.st32(obj + 0x2Cu, 0);
        handleAt = 0x6B43B0u;
    }
    const uint32_t h = g.ld32(handleAt);
    setReg(ctx, 5, h);
    setReg(ctx, 4, 0x700000u);
    if (h == g.ld32(0x701A70u))
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    setReg(ctx, 4, f.at(0));
    if (g.ld32(h) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), h);
    g.st32(f.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
