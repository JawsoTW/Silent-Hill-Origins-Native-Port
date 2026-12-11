// 0x1C4280 Restart_1C4280(obj, ...): copies the start values back (float +0x2D0 = +0x2D4, word +0x2D8 = +0x2DC),
// then 0x1C43A0 with the same arguments.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4280, Restart_1C4280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    ctx->f[0] = ldf(rdram, obj + 0x2D4u);
    const uint32_t start = ld32(rdram, obj + 0x2DCu);
    setReg(ctx, 3, start);
    stf(rdram, obj + 0x2D0u, ctx->f[0]);
    st32(rdram, obj + 0x2D8u, start);
    call(rdram, ctx, runtime, 0x1C43A0u, {});
    retVoid(ctx);
}
