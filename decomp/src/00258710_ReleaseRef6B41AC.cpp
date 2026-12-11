// 0x258710 ReleaseRef6B41AC(x): counts down the reference count at 0x6B41AC and runs 0x258660(x) when it reaches 0;
// returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258710, ReleaseRef6B41AC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(0x6B41ACu) - 1u;
    g.st32(0x6B41ACu, count);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x258660u);
    return ret(ctx, x);
}
