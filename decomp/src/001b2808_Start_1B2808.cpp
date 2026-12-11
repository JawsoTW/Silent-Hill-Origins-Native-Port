// 0x1B2808 Start_1B2808(obj, x): 0x1EFC50(*0x6B4120, 0, 0, 1, 0, 2.5f) for x, else 0x1EFD78(*0x6B4120, 0, 0, 0, 2.5f);
// obj+0x20 = x, 0x40 bytes at obj+0xF8 cleared, obj+0x1C = 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2808, Start_1B2808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    ctx->f[12] = 2.5f;
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
    else
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 0, 0});
    g.st32(obj + 0x20u, x);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, 0, 0x40u});
    setReg(ctx, 3, 1);
    g.st32(obj + 0x1Cu, 1);
    retVoid(ctx);
}
