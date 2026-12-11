// 0x2860B8 ModeOffset(obj): obj's +8 - 2 for mode (+0xC) 1, +8 - 3 for mode 2; any other mode reports error 0x102
// (code 1 via 0x24A120, the error block on the stack to 0x24A068) and returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2860B8, ModeOffset, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t mode = g.ld32(obj + 0xCu);
    setReg(ctx, 3, mode);
    if (mode == 1)
        return ret(ctx, g.ld32(obj + 8u) - 2u);
    if (mode == 2)
        return ret(ctx, g.ld32(obj + 8u) - 3u);
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 0x102u);
    setReg(ctx, 2, 0x102u);
    call(rdram, ctx, runtime, 0x24A120u, {1});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
