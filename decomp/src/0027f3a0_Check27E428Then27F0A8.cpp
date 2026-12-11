// 0x27F3A0 Check27E428Then27F0A8(obj): calls 0x27E428(obj's +0x18) and, when that gives non-zero, 0x27F0A8(obj).
// Returns 1 either way.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F3A0, Check27E428Then27F0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x27E428u, {g.ld32(obj + 0x18u)});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x27F0A8u, {obj});
    return ret(ctx, 1);
}
