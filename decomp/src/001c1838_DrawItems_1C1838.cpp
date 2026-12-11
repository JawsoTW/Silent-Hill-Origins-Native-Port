// 0x1C1838 DrawItems_1C1838(obj, x, t f12): color {0xFF, 0xFF, 0xFF, obj+0x253} on the stack, and 0x1C07C0(obj, x,
// item, &color, t) for each item of the list at obj+0x318 (+0 item, +4 next).
// the prologue's saves, which 0x1C07C0 sees next to the color
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1838, DrawItems_1C1838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const float t = ctx->f[12];
    Frame f(ctx, 0x70);
    auto saveQ = [&](uint32_t off, int r)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(f.at(off), q[0]);
        g.st64(f.at(off + 8u), q[1]);
    };
    saveQ(0x50u, 16);
    saveQ(0x40u, 17);
    saveQ(0x30u, 18);
    g.st64(f.at(0x20u), reg64(ctx, 31));
    g.stf(f.at(0x60u), ctx->f[20]);
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x10u), 0, 4});
    const uint32_t alpha = g.ld8(obj + 0x253u);
    g.st8(f.at(0x12u), 0xFF);
    g.st8(f.at(0x13u), static_cast<uint8_t>(alpha));
    g.st8(f.at(0x10u), 0xFF);
    g.st8(f.at(0x11u), 0xFF);
    const uint32_t color = g.ld32(f.at(0x10u));
    g.st32(f.at(0), color);
    setReg(ctx, 2, color);
    setReg(ctx, 3, alpha);
    for (uint32_t node = g.ld32(obj + 0x318u); node != 0; node = g.ld32(node + 4u))
    {
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x1C07C0u, {obj, x, g.ld32(node), f.at(0)});
    }
    retVoid(ctx);
}
