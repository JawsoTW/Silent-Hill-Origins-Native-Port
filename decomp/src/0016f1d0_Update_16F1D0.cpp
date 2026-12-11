// 0x16F1D0 Update_16F1D0(obj): func_1D7588 (0x1D7588)(obj) with 1.0 and the float at +0x58; when +0x64 is set,
// removes obj + 0x44 and obj + 0x4C from the list at obj + 0x38 (func_1FEC30 (0x1FEC30)); then removes 0x6F8880 too
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16F1D0, Update_16F1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = 1.0f;
    ctx->f[13] = g.ldf(obj + 0x58);
    call(rdram, ctx, runtime, 0x1D7588u);
    if (g.ld32(obj + 0x64) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    retVoid(ctx);
}
