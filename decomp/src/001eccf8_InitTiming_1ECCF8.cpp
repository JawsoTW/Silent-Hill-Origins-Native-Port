// 0x1ECCF8 InitTiming_1ECCF8(obj): 0x1ECDA0(obj), then floats +0x3C = 1.0, +0x30 = 1/24, +0x44 = 10.0 and words +4,
// +0x40, +0x34, +0x4C, +0x48 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECCF8, InitTiming_1ECCF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1ECDA0u);
    ctx->f[0] = 1.0f;
    const uint32_t k24 = 0x3D2AAAABu;
    std::memcpy(&ctx->f[1], &k24, 4);
    ctx->f[2] = 10.0f;
    g.stf(obj + 0x3Cu, 1.0f);
    g.st32(obj + 0x30u, k24);
    g.stf(obj + 0x44u, 10.0f);
    g.st32(obj + 4u, 0);
    g.st32(obj + 0x40u, 0);
    g.st32(obj + 0x34u, 0);
    g.st32(obj + 0x4Cu, 0);
    g.st32(obj + 0x48u, 0);
    retVoid(ctx);
}
