// 0x1AA240 AddItem_1A96F8(obj, a, b, key): p = 0x1A96F8(obj + 0xD0, key, b, key); if p: p+8 = 0, p+0 = a, p+4 = b,
// float p+0xC = float p+8 (the 0 just stored), p+0x1C = -1, p+0x10, +0x14, +0x18 = 0. Returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA240, AddItem_1A96F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    setReg64(ctx, 5, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x1A96F8u, {arg(ctx, 0) + 0xD0u});
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 == 0)
        return retVoid(ctx);
    const uint32_t p = static_cast<uint32_t>(p64);
    g.st32(p + 8u, 0);
    g.st32(p, a);
    const float z = g.ldf(p + 8u);
    ctx->f[0] = z;
    g.st32(p + 4u, b);
    g.stf(p + 0xCu, z);
    g.st32(p + 0x1Cu, 0xFFFFFFFFu);
    g.st32(p + 0x14u, 0);
    g.st32(p + 0x10u, 0);
    g.st32(p + 0x18u, 0);
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
