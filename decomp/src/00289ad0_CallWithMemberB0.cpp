// 0x289AD0 CallWithMemberB0(obj, ...): 0x288A98(obj->field_B0, ...) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289AD0, CallWithMemberB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x288A98u, {g.ld32(arg(ctx, 0) + 0xB0u)});
    ctx->pc = reg(ctx, 31);
}
