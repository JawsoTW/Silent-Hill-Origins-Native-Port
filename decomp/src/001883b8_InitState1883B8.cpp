// 0x1883B8 InitState1883B8(obj, x, more): obj's +0 +4 +0x10 +0x14 +0x18 +0x24 +0x28 +0x2C = 0, +8 = 2.0,
// +0x20 = 1; more (all 64 bits) is 0: returns obj + 0x10 (f0 = 2.0); else returns 0x188410(the arguments as they
// came)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1883B8, InitState1883B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.stf(obj + 8, 2.0f);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x20, 1);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    if (reg64(ctx, 6) == 0)
    {
        ctx->f[0] = 2.0f;
        ret(ctx, obj + 0x10);
        return;
    }
    call(rdram, ctx, runtime, 0x188410u);
    retVoid(ctx);
}
