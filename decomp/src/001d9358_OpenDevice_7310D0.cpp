// 0x1D9358 OpenDevice_7310D0(): h = 0x2DC470(0x7310D0, 1), kept at 0x6B3C2C; when h is not 0: 0x10ADF8(),
// 0x2DC648(), 0x2EA3F8() when 0x2E1B50() is not 0, and the flag at 0x339E08 = 1; otherwise the flag = 0. Returns the
// flag. (Names are guesses.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9358, OpenDevice_7310D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2DC470u, {0x7310D0u, 1u});
    const uint32_t h = reg(ctx, 2);
    g.st32(0x6B3C2Cu, h);
    if (reg64(ctx, 2) == 0)
    {
        g.st32(0x339E08u, 0);
        ret(ctx, g.ld32(0x339E08u));
        return;
    }
    call(rdram, ctx, runtime, 0x10ADF8u);
    call(rdram, ctx, runtime, 0x2DC648u);
    call(rdram, ctx, runtime, 0x2E1B50u);
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x2EA3F8u);
    g.st32(0x339E08u, 1);
    ret(ctx, g.ld32(0x339E08u));
}
