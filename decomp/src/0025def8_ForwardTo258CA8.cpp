// 0x25DEF8 ForwardTo258CA8(a, b, object): a callback adaptor; returns 0x258CA8(object+0x54's word, object, a,
// object + 0x20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25DEF8, ForwardTo258CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), object = reg64(ctx, 6);
    setReg64(ctx, 2, a);
    setReg64(ctx, 5, object);
    setReg(ctx, 7, static_cast<uint32_t>(object) + 0x20u);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(object) + 0x54u));
    setReg64(ctx, 6, a);
    call(rdram, ctx, runtime, 0x258CA8u);
    ctx->pc = reg(ctx, 31);
}
