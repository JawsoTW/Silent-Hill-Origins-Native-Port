// 0x29AAE8 FlushIfFlags6000(stream): when the stream's object (+0) has a bit of 0x6000 set in its flags at +0x10,
// returns 0x299960(stream); else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29AAE8, FlushIfFlags6000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, obj);
    const uint32_t bits = static_cast<uint32_t>(g.ld64(obj + 0x10u)) & 0x6000u;
    setReg(ctx, 2, bits);
    if (bits == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x299960u);
    ctx->pc = reg(ctx, 31);
}
