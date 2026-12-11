// 0x1B9CA8 Start_1B9CA8(obj): runs 0x1AEF80(obj), then 0x1B4548(+0x270's object, 0, 1, 45.0f); +0x274 = +0x278 = 1
// and the floats +0x284 = +0x27C = 0. v0 = 1, f0 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9CA8, Start_1B9CA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    setReg(ctx, 1, 0x42340000u);
    ctx->f[12] = asFloat(0x42340000u); // 45.0
    call(rdram, ctx, runtime, 0x1B4548u, {g.ld32(obj + 0x270u), 0u, 1u});
    ctx->f[0] = 0.0f;
    g.st32(obj + 0x274u, 1);
    g.stf(obj + 0x284u, ctx->f[0]);
    g.st32(obj + 0x278u, 1);
    g.stf(obj + 0x27Cu, ctx->f[0]);
    ret(ctx, 1);
}
