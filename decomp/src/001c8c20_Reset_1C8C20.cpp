// 0x1C8C20 Reset_1C8C20(obj): clears +0x26C/+0x270/+0x274/+0x27C with +0x278 = 1 and calls 0x1C8D38(obj) with
// f12 = 45.0; clears +0x398/+0x3A8/+0x3AC/+0x3B0, copies the 12 bytes at 0x69F9A0 to +0x39C and calls
// 0x1CA0A0(obj, 0). Then +0x3C8 = 6, +0x3B4 = 0, +0x3B8/+0x3BC/+0x3C0 = 0.0, the four words +0x3CC..+0x3D8 = 6 and
// the six floats +0x2D4..+0x2E8 of each of the five 0x28-byte rows from +0x2D4 = 0.0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C8C20, Reset_1C8C20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x274u, 0);
    g.st32(obj + 0x26Cu, 0);
    g.st32(obj + 0x270u, 0);
    g.st32(obj + 0x27Cu, 0);
    g.st32(obj + 0x278u, 1);
    setReg(ctx, 2, 1);
    ctx->f[12] = 45.0f;
    call(rdram, ctx, runtime, 0x1C8D38u, {});
    g.st32(obj + 0x398u, 0);
    g.st32(obj + 0x3ACu, 0);
    g.st32(obj + 0x3A8u, 0);
    g.st32(obj + 0x3B0u, 0);
    const uint32_t kDefault = 0x69F9A0u;
    const uint32_t w0 = g.ld32(kDefault), w1 = g.ld32(kDefault + 4u), w2 = g.ld32(kDefault + 8u);
    g.st32(obj + 0x39Cu, w0);
    g.st32(obj + 0x3A0u, w1);
    g.st32(obj + 0x3A4u, w2);
    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 6, w2);
    setReg(ctx, 8, kDefault);
    call(rdram, ctx, runtime, 0x1CA0A0u, {obj, 0});
    g.st32(obj + 0x3C8u, 6);
    g.st32(obj + 0x3B4u, 0);
    g.stf(obj + 0x3B8u, 0.0f);
    g.stf(obj + 0x3C0u, 0.0f);
    g.stf(obj + 0x3BCu, 0.0f);
    for (uint32_t off = 0x3D8u; off >= 0x3CCu; off -= 4u)
        g.st32(obj + off, 6);
    for (uint32_t row = obj + 0x2D4u; row < obj + 0x39Cu; row += 0x28u)
        for (uint32_t k = 6; k-- > 0;)
            g.stf(row + k * 4u, 0.0f);
    ctx->f[0] = 0.0f;
    setReg(ctx, 3, obj + 0x39Cu);
    ret(ctx, 0);
}
