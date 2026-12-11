// 0x29C580 GetStatic6B41C8(): the object at 0x6B41C8, set up on first use: if its first word is still 0, runs
// 0x1FAC38(0x6B41C8, 0x6ADA88). Returns 0x6B41C8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C580, GetStatic6B41C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = 0x6B41C8u;
    setReg(ctx, 3, 0x6B0000u);
    const uint32_t first = g.ld32(object);
    setReg(ctx, 2, first);
    if (first == 0)
        call(rdram, ctx, runtime, 0x1FAC38u, {object, 0x6ADA88u});
    ret(ctx, object);
}
