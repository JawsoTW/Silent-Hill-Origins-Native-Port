// 0x25EF90 SetCurrentFrameAndNotify(unused, holder): with r = *holder: 0 when r's short at +0 is 0; else r+0x18 =
// r+4 and, unless bit 0 of r+0xC is set, the engine's callback at 0x730FE8(1, 0); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EF90, SetCurrentFrameAndNotify, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t r = g.ld32(arg(ctx, 1));
    setReg(ctx, 5, r);
    if (g.ld16(r) == 0)
        return ret(ctx, 0);
    const uint32_t bit = g.ld32(r + 0xCu) & 1u;
    const uint32_t w4 = g.ld32(r + 4u);
    g.st32(r + 0x18u, w4);
    setReg(ctx, 3, w4);
    if (bit != 0)
        return ret(ctx, 1);
    const uint32_t fn = g.ld32(0x730FE8u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {1, 0});
    return ret(ctx, 1);
}
