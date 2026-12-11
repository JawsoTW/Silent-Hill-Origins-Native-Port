// 0x1B2920 Start_1B2920(obj, a, b): obj+0x220 = b, +0x224 = a, +0x21C = +0x218 = 1, clears 0x40 bytes at obj+0xF8,
// then 0x1EFC50(*0x6B4120, 0, 0, 1, 0, 5.0f).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2920, Start_1B2920, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    g.st32(obj + 0x220u, b);
    g.st32(obj + 0x224u, a);
    g.st32(obj + 0x21Cu, 1);
    g.st32(obj + 0x218u, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, 0, 0x40u});
    ctx->f[12] = 5.0f;
    call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
    retVoid(ctx);
}
