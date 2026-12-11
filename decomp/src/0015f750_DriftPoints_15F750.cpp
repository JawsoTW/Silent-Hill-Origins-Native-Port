// 0x15F750 DriftPoints_15F750(fx, owner, points, count, half-width f12, height f13): moves a cloud of points (16
// bytes each) around the owner's position ((owner+0x14)+0x40)+0x40. The drift offset fx+0x88 / +0x8C moves by
// sin / cos of the heading fx+0x90 (Sinf26C590 / Cosf26C3A0) times dt (owner+8) times the speed fx+0x9C; the heading
// turns by dt * fx+0xA8, the tilt fx+0x94 by -dt * fx+0xAC. Each point moves by (sin, cos)(tilt) * dt * fx+0xA4 in
// x / z and in y by dt * fx+0x98, the noise Bilinear64_33A640 (0x1DA5B8)(x + offset x, z + offset z) * dt * fx+0xA0
// and, with fx+0xB4 set, by the owner's height change since fx+0xB0 (whose new height also goes to fx+0x40 -> +0x44).
// Points leaving the box (position +- half-width in x / z, 0..height in y) wrap to the other side.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15F750, DriftPoints_15F750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    const uint32_t owner = arg(ctx, 1);
    uint32_t point = arg(ctx, 2);
    const uint32_t count = arg(ctx, 3);
    const float half = ctx->f[12], height = ctx->f[13];
    if (point == 0)
        return retVoid(ctx); // v0 / f0 as the caller left them
    const Frame frame(ctx, 0xD0);
    call(rdram, ctx, runtime, 0x3124F4u, {frame.at(0), 0, 0xC}); // memset

    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s and c.lt.s go through the recompiler's FPU helpers.
    const float width = add_s(half, half);
    // the box around the owner's position: min corner at sp+0x20, max corner at sp+0x30 (y kept)
    const uint32_t ownerFrame = g.ld32(g.ld32(owner + 0x14) + 0x40);
    const uint64_t posLow = g.ldu64(ownerFrame + 0x40);
    const uint32_t posZ = g.ld32(ownerFrame + 0x48);
    const uint32_t lo = frame.at(0x20), hi = frame.at(0x30);
    g.st64(frame.at(0x10), posLow);
    g.st32(frame.at(0x18), posZ);
    g.st64(hi, posLow);
    g.st32(hi + 8, posZ);
    g.st64(lo, posLow);
    g.st32(lo + 8, posZ);
    g.stf(lo, sub_s(g.ldf(lo), half));
    g.stf(lo + 8, sub_s(g.ldf(lo + 8), half));
    g.stf(hi, add_s(g.ldf(hi), half));
    g.stf(hi + 8, add_s(g.ldf(hi + 8), half));
    setReg(ctx, 4, posZ); // the copies' registers, which the sine still sees
    setReg64(ctx, 6, posLow);

    const auto sine = [&](uint32_t at) {
        ctx->f[12] = g.ldf(at);
        call(rdram, ctx, runtime, 0x26C590u);
        return ctx->f[0];
    };
    const auto cosine = [&](uint32_t at) {
        ctx->f[12] = g.ldf(at);
        call(rdram, ctx, runtime, 0x26C3A0u);
        return ctx->f[0];
    };
    const auto dt = [&]() { return g.ldf(owner + 8); };
    // the drift offset and the two angles
    float s = sine(fx + 0x90);
    g.stf(fx + 0x88, add_s(g.ldf(fx + 0x88), mul_s(mul_s(s, dt()), g.ldf(fx + 0x9C))));
    float c = cosine(fx + 0x90);
    g.stf(fx + 0x8C, add_s(g.ldf(fx + 0x8C), mul_s(mul_s(c, dt()), g.ldf(fx + 0x9C))));
    g.stf(fx + 0x90, add_s(g.ldf(fx + 0x90), mul_s(dt(), g.ldf(fx + 0xA8))));
    g.stf(fx + 0x94, sub_s(g.ldf(fx + 0x94), mul_s(dt(), g.ldf(fx + 0xAC))));
    s = sine(fx + 0x94);
    const float rise = mul_s(g.ldf(fx + 0x98), dt());
    const float stepX = mul_s(mul_s(s, dt()), g.ldf(fx + 0xA4));
    c = cosine(fx + 0x94);
    ctx->f[0] = mul_s(c, dt());
    const float noiseScale = mul_s(dt(), g.ldf(fx + 0xA0));
    const float stepZ = mul_s(ctx->f[0], g.ldf(fx + 0xA4));
    float lift = 0.0f;
    if (g.ld32(fx + 0xB4) != 0)
    {
        const uint32_t ownerObj = g.ld32(owner + 0x14);
        setReg(ctx, 2, ownerObj);
        ctx->f[0] = g.ldf(g.ld32(ownerObj + 0x40) + 0x44);
        lift = sub_s(ctx->f[0], g.ldf(fx + 0xB0));
        setReg(ctx, 4, g.ld32(fx + 0x40));
        g.stf(g.ld32(fx + 0x40) + 0x44, ctx->f[0]);
    }
    else
        setReg(ctx, 2, 0); // v0 = fx+0xB4

    for (int32_t left = int32_t(count); left > 0; --left, point += 0x10)
    {
        ctx->f[12] = add_s(g.ldf(point), g.ldf(fx + 0x88));
        ctx->f[13] = add_s(g.ldf(point + 8), g.ldf(fx + 0x8C));
        call(rdram, ctx, runtime, 0x1DA5B8u);
        const float noise = mul_s(ctx->f[0], noiseScale);
        const float x = add_s(g.ldf(point), stepX);
        const float z = add_s(g.ldf(point + 8), stepZ);
        const float y = add_s(add_s(g.ldf(point + 4), noise), add_s(lift, rise));
        g.stf(point, x);
        g.stf(point + 8, z);
        g.stf(point + 4, y);
        if (lt_s(x, g.ldf(lo)))
            g.stf(point, add_s(x, width));
        if (lt_s(g.ldf(point + 8), g.ldf(lo + 8)))
            g.stf(point + 8, add_s(g.ldf(point + 8), width));
        if (lt_s(g.ldf(hi), g.ldf(point)))
            g.stf(point, sub_s(g.ldf(point), width));
        if (lt_s(g.ldf(hi + 8), g.ldf(point + 8)))
            g.stf(point + 8, sub_s(g.ldf(point + 8), width));
        if (lt_s(g.ldf(point + 4), 0.0f))
            g.stf(point + 4, add_s(g.ldf(point + 4), height));
        ctx->f[0] = g.ldf(point + 4);
        if (lt_s(height, ctx->f[0]))
        {
            ctx->f[0] = sub_s(ctx->f[0], height);
            g.stf(point + 4, ctx->f[0]);
        }
    }
    retVoid(ctx); // v0 / f0 as left above
}
