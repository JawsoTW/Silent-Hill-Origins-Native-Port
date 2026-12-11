// 0x29C4F0 GetStatic735EB0(): the object at 0x735EB0, set up on first use: if its first word is still 0, makes sure
// 0x6B41D0 is set up (0x29C540) and runs 0x1FAC18(0x735EB0, 0x6ADA70, 0x6B41D0). Returns 0x735EB0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4F0, GetStatic735EB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = 0x735EB0u;
    setReg(ctx, 3, 0x730000u);
    const uint32_t first = g.ld32(object);
    setReg(ctx, 2, first);
    if (first == 0)
    {
        call(rdram, ctx, runtime, 0x29C540u);
        call(rdram, ctx, runtime, 0x1FAC18u, {object, 0x6ADA70u, 0x6B41D0u});
    }
    ret(ctx, object);
}
