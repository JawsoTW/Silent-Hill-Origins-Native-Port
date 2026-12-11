// 0x18ADB0 PlaceOnPath_18ADB0(obj): for the position (x, z) = (obj+0x80, obj+0x88), PickTwo_18A2A8 (0x18A2A8)(obj,
// &pair, 0) picks the two path points around it; when it finds them, obj+0x94 / +0x98 get the values +0x4C / +0x50 of
// the two points interpolated by x / z between their parts' +0 / +8 coordinates (GetPart40 (0x13C330), turned into
// integers by SoftFloatToUInt (0x1F8088)). Then the direction obj+0x70..+0x78, flattened (y = 0) and normalised (Dot3
// (0x1190B0), sqrt; left as it is when the length is not above 0), gives obj+0x9C = the angle to the forward axis
// from SideAxes_18A388 (0x18A388)(obj, &forward, &side, 0) (Acosf26CC80 (0x26CC80)), turned into 2pi - angle when it
// points against the side axis. Clears obj+0x90.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x18ADB0, PlaceOnPath_18ADB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t pos = frame.at(0), pair = frame.at(0x10), dir = frame.at(0x20), forward = frame.at(0x30),
                   side = frame.at(0x40);
    ctx->f[1] = g.ldf(obj + 0x80);
    ctx->f[0] = g.ldf(obj + 0x88);
    g.stf(pos, ctx->f[1]);
    g.stf(pos + 4, ctx->f[0]);
    if (call(rdram, ctx, runtime, 0x18A2A8u, {obj, pair, 0}) != 0)
    {
        // one coordinate: the position between the two points' parts, mapped onto their values at +value
        const auto interpolate = [&](uint32_t coord, uint32_t at, uint32_t value) {
            const float a0 = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + coord);
            const float b = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair + 4)}) + coord);
            const float a = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + coord);
            const float span = sub_s(b, a);
            const float offset = sub_s(g.ldf(at), a0);
            const float hi = g.ldf(g.ld32(pair + 4) + value), lo = g.ldf(g.ld32(pair) + value);
            ctx->f[1] = lo;
            ctx->f[0] = sub_s(hi, lo);
            ctx->f[12] = add_s(mul_s(div_s(offset, span), ctx->f[0]), lo);
            return call(rdram, ctx, runtime, 0x1F8088u);
        };
        g.st32(obj + 0x94, interpolate(0, pos, 0x4C));
        g.st32(obj + 0x98, interpolate(8, pos + 4, 0x50));
    }

    // the direction, through the stack as the game copies it (t0 / t1 keep the last copy)
    g.stu64(pair, g.ldu64(obj + 0x70));
    g.st32(pair + 8, g.ld32(obj + 0x78));
    const uint64_t xy = g.ldu64(pair);
    const uint32_t z = g.ld32(pair + 8);
    g.stu64(dir, xy);
    g.st32(dir + 8, z);
    setReg64(ctx, 8, xy);
    setReg(ctx, 9, z);
    call(rdram, ctx, runtime, 0x18A388u, {obj, forward, side, 0});
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    const float length = sqrt_s(ctx->f[0]);
    ctx->f[1] = length;
    ctx->f[0] = 0.0f;
    float scale = length;
    if (lt_s(0.0f, length))
    {
        ctx->f[0] = 1.0f;
        scale = div_s(1.0f, length);
    }
    const float x = mul_s(g.ldf(dir), scale), y = mul_s(g.ldf(dir + 4), scale), zz = mul_s(g.ldf(dir + 8), scale);
    g.stf(dir, x);
    g.stf(dir + 4, y);
    g.stf(dir + 8, zz);
    ctx->f[2] = g.ldf(forward);
    ctx->f[4] = g.ldf(forward + 4);
    ctx->f[3] = g.ldf(forward + 8);
    ctx->f[0] = mul_s(y, ctx->f[4]);
    ctx->f[1] = mul_s(zz, ctx->f[3]);
    ctx->f[12] = add_s(add_s(mul_s(x, ctx->f[2]), ctx->f[0]), ctx->f[1]);
    call(rdram, ctx, runtime, 0x26CC80u);
    float angle = ctx->f[0];
    ctx->f[3] = g.ldf(side);
    ctx->f[4] = g.ldf(side + 4);
    const float px = mul_s(g.ldf(dir), ctx->f[3]);
    ctx->f[2] = mul_s(g.ldf(dir + 4), ctx->f[4]);
    ctx->f[3] = g.ldf(side + 8);
    ctx->f[4] = 0.0f;
    ctx->f[0] = mul_s(g.ldf(dir + 8), ctx->f[3]);
    ctx->f[1] = add_s(add_s(px, ctx->f[2]), ctx->f[0]);
    if (lt_s(ctx->f[1], 0.0f))
    {
        ctx->f[0] = fbits(0x40C90FDBu); // 2pi
        angle = sub_s(ctx->f[0], angle);
    }
    ctx->f[5] = angle;
    g.stf(obj + 0x9C, angle);
    g.st32(obj + 0x90, 0);
    retVoid(ctx);
}
