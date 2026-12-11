// 0x248910 CloseEngineLists(x): 0x249A50(0x730FEC + offset) and 0x249A40(0x730FE8 + offset) for the module offset at
// 0x6B4188, then counts down 0x6B418C; returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248910, CloseEngineLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x249A50u, {g.ld32(0x6B4188u) + 0x730FECu});
    call(rdram, ctx, runtime, 0x249A40u, {g.ld32(0x6B4188u) + 0x730FE8u});
    const uint32_t count = g.ld32(0x6B418Cu) - 1u;
    g.st32(0x6B418Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
