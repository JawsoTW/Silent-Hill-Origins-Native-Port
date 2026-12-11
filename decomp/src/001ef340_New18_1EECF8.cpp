// 0x1EF340 New18_1EECF8(): p = 0x2023C0(0x18, 2) (allocates 0x18 bytes), then returns 0x1EECF8(p) (the constructor).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EF340, New18_1EECF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2023C0u, {0x18u, 2u});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1EECF8u);
    retVoid(ctx);
}
