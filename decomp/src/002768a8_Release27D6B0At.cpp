// 0x2768A8 Release27D6B0At(obj, offset): when the word at obj + offset is set, 0x27D6B0(it) and clears it; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2768A8, Release27D6B0At, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t at = obj + arg(ctx, 1);
    const uint32_t value = g.ld32(at);
    setReg(ctx, 4, value);
    setReg(ctx, 2, obj);
    if (value != 0)
    {
        call(rdram, ctx, runtime, 0x27D6B0u);
        g.st32(at, 0);
    }
    return ret(ctx, obj);
}
