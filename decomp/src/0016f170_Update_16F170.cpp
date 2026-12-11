// 0x16F170 Update_16F170(obj): func_1D7588 (0x1D7588)(obj) with the floats at +0x5C and +0x54; then when the
// float at +0x60 is above 0 it goes to +0x68 and func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16F170, Update_16F170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = g.ldf(obj + 0x5C);
    ctx->f[13] = g.ldf(obj + 0x54);
    call(rdram, ctx, runtime, 0x1D7588u);
    ctx->f[1] = g.ldf(obj + 0x60);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, ctx->f[0] < ctx->f[1]))
    {
        g.st32(obj + 0x68, g.ld32(obj + 0x60));
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    retVoid(ctx);
}
