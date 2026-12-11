// 0x2728C8 CallWithMember8Twice(obj): v = the doubleword at obj+8; 0x1F7BF0(v, v). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2728C8, CallWithMember8Twice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t value = g.ld64(arg(ctx, 0) + 8u);
    setReg64(ctx, 4, value);
    setReg64(ctx, 5, value);
    call(rdram, ctx, runtime, 0x1F7BF0u);
    ret(ctx, 0);
}
