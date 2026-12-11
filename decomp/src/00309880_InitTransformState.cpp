// 0x309880 InitTransformState (st): resets the state block: +0 = 1, a 3x4 identity-like layout at +4 .. +0x38 (+0x10, +0x2C = 1), +0x3C = 0x38,
// +0x44 = +0x58 = 1; six values 0x26C3A0(f12 = gp-0x7CC8) at +0x48 .. +0x64; +0x68 .. +0xB0 filled with gp-0x7CC4 and the
// value at 0x6B3DD0 in (x, x, y) triples; +0x40, +0x54, +0x8C = 0; returns st
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x309880, InitTransformState, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t st = arg(ctx, 0), gp = reg(ctx, 28);
    const uint64_t st64 = reg64(ctx, 4);
    const float one = fbits(0x3F800000u);
    g.st32(st, 1);
    for (uint32_t o : {0x14u, 0x18u, 0x1Cu, 0x30u, 0x34u, 0x38u, 4u})
        g.st32(st + o, 0);
    g.st32(st + 8, 0);
    g.st32(st + 0xC, 0);
    g.stf(st + 0x10, one);
    g.st32(st + 0x20, 0);
    g.st32(st + 0x24, 0);
    g.st32(st + 0x28, 0);
    g.stf(st + 0x2C, one);
    const float angle = g.ldf(gp - 0x7CC8);
    g.stf(st + 0x44, one);
    g.st32(st + 0x40, 0);
    g.st32(st + 0x3C, 0x38);
    auto value = [&] {
        ctx->f[12] = angle;
        jal(rdram, ctx, runtime, 0x26C3A0u);
        return ctx->f[0];
    };
    const float v1 = value();
    const float x = g.ldf(gp - 0x7CC4);
    g.stf(st + 0x48, v1);
    const float v2 = value();
    g.stf(st + 0x4C, v2);
    const float v3 = value();
    g.stf(st + 0x58, one);
    const float y = g.ldf(0x6B3DD0u);
    g.stf(st + 0x68, x);
    g.stf(st + 0x6C, x);
    g.stf(st + 0x70, y);
    g.st32(st + 0x54, 0);
    g.stf(st + 0x50, v3);
    const float v4 = value();
    g.stf(st + 0x74, x);
    g.stf(st + 0x78, x);
    g.stf(st + 0x7C, y);
    g.stf(st + 0x5C, v4);
    const float v5 = value();
    g.stf(st + 0x60, v5);
    const float v6 = value();
    g.stf(st + 0xAC, x);
    g.stf(st + 0xB0, y);
    for (uint32_t o : {0x80u, 0x90u, 0x9Cu}) // (x, x, y) triples; 0x8C is cleared below
    {
        g.stf(st + o, x);
        g.stf(st + o + 4, x);
        g.stf(st + o + 8, y);
    }
    g.stf(st + 0xA8, x);
    g.stf(st + 0x64, v6);
    g.st32(st + 0x8C, 0);
    setReg64(ctx, 2, st64);
    retVoid(ctx);
}
