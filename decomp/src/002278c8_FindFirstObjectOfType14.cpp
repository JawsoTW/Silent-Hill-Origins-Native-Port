// 0x2278C8 FindFirstObjectOfType14(owner): result = NULL; 0x2274B0(owner, 0x14, 0x2277E8, &result), the callback at
// 0x2277E8 storing what it finds in result (a stack word). Returns result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2278C8, FindFirstObjectOfType14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t result = stackFrame.at(0);
    g.st32(result, 0);
    setReg(ctx, 5, 0x14);
    setReg(ctx, 6, 0x2277E8u);
    setReg(ctx, 7, result);
    call(rdram, ctx, runtime, 0x2274B0u);
    ret(ctx, g.ld32(result));
}
