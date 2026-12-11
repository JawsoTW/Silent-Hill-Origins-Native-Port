// 0x2C68C8 ApplyHitToBoth (pair, hit): 0x2A9FA8(a->+8, a->+0x10, 0, &-hit->+0x100.., t0 = hit) on the first body a = pair->+0 (0 gives 0);
// then hit->+0xD0 = hit->+0x50 (+ 16 * hit->+0x54 when that is 5 or more) and 0x2A9FA8(b->+8, b->+0x10, 1, hit + 0x100,
// t0 = hit + 0x80) on the second b = pair->+4; returns whether that worked
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2C68C8, ApplyHitToBoth, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t hit64 = reg64(ctx, 5);
    const uint32_t pair = arg(ctx, 0), hit = static_cast<uint32_t>(hit64);
    const uint32_t base = g.ld32(hit + 0x50);
    Frame frame(ctx, 0x50);
    const uint32_t dir = frame.at(0);
    const float x = neg_s(g.ldf(hit + 0x100)), y = neg_s(g.ldf(hit + 0x104)), z = neg_s(g.ldf(hit + 0x108));
    g.stf(dir + 0, x);
    g.stf(dir + 4, y);
    g.stf(dir + 8, z);
    const uint32_t a = g.ld32(pair);
    setReg64(ctx, 8, hit64);
    jal(rdram, ctx, runtime, 0x2A9FA8u, {g.ld32(a + 8), g.ld32(a + 0x10), 0u, dir});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(hit + 0xD0, base);
    if (g.ld16(hit + 0x54) >= 5)
        g.st32(hit + 0xD0, base + (g.ld16(hit + 0x54) << 4));
    const uint32_t b = g.ld32(pair + 4);
    setReg(ctx, 8, hit + 0x80);
    jal(rdram, ctx, runtime, 0x2A9FA8u, {g.ld32(b + 8), g.ld32(b + 0x10), 1u, hit + 0x100});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
