// 0x1C13F0 Start_1C13F0(obj, on, x): 0x1EFC50(*0x6B4120, 0, 0, 1, 0) when on, else 0x1EFD78(*0x6B4120, 0, 0, 0); then
// obj+0x304 = x, obj+0x308 = 1 and 0x40 bytes at obj+0x44's +0xF8 are cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C13F0, Start_1C13F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 2);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
    else
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 0, 0});
    const uint32_t p = g.ld32(obj + 0x44u);
    g.st32(obj + 0x304u, x);
    g.st32(obj + 0x308u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {p + 0xF8u, 0, 0x40u});
    retVoid(ctx);
}
