// 0x12BB50 Restart_12BB50(obj): when the float at obj + 0xC1C is 0 or less, obj->+0xF04 = obj->+0xF00 = 0;
// then func_126A28 (0x126A28)(obj + 0x40, 1) and returns func_1019F0 (0x1019F0)(obj + 0x40)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BB50, Restart_12BB50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0xC1C);
    if (setCC(ctx, ctx->f[0] <= ctx->f[1]))
    {
        g.st32(obj + 0xF04, 0);
        g.st32(obj + 0xF00, 0);
    }
    call(rdram, ctx, runtime, 0x126A28u, {obj + 0x40, 1});
    call(rdram, ctx, runtime, 0x1019F0u, {obj + 0x40});
    retVoid(ctx);
}
