// 0x28F338 SizeWithChild68(obj): 0x70 + 0xC, plus 0x223278(the child at +0x68) when there is one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28F338, SizeWithChild68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t child = g.ld32(arg(ctx, 0) + 0x68u);
    setReg(ctx, 4, child);
    uint32_t size = 0x70u;
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x223278u);
        size = reg(ctx, 2) + 0x70u;
    }
    return ret(ctx, size + 0xCu);
}
