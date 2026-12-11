// 0x1D67E0 Toggle6F8848Timer(on, key): only when key is 0xFFFF (else returns 0xFFFF and does nothing). If on:
// 0x6F8840 = 0x1FC9A8(0x6A1478), then 0x1FE1A8(0x6F8848, 0x6A1478, 0x1D6858, 0x90) (starts it with the handler at
// 0x1D6858); if not, 0x1FD730(0x6F8848, 2) (stops it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D67E0, Toggle6F8848Timer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x6A1478u});
        g.st32(0x6F8840u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8848u, 0x6A1478u, 0x1D6858u, 0x90u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F8848u, 2u});
    }
    retVoid(ctx);
}
