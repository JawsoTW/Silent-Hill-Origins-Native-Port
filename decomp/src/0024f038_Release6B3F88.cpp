// 0x24F038 Release6B3F88(x): unlinks the entry in the engine slot 0x730FC8 + (the offset at 0x6B3F88) when there is one (0x24C418),
// then counts down 0x6B3F8C; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24F038, Release6B3F88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6B3F88u) + rw_engine::kGlobals;
    const uint32_t entry = g.ld32(slot);
    setReg(ctx, 3, slot);
    setReg(ctx, 2, rw_engine::kGlobals);
    if (entry != 0)
        call(rdram, ctx, runtime, 0x24C418u, {entry});
    const uint32_t count = g.ld32(0x6B3F8Cu) - 1u;
    g.st32(0x6B3F8Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
