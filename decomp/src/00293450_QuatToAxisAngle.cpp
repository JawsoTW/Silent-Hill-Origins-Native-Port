// 0x293450 QuatToAxisAngle(quat, axis, angle): splits a quaternion {x, y, z, w} into a unit axis and an angle.
// length = |xyz|; half = 0x26CE80(length, w) (an atan2); when half > gp[-0x7F80] the axis is -xyz / length and the
// angle (gp[-0x7F7C] - half) * gp[-0x7F78], else xyz / length and half * gp[-0x7F74]. A zero length gives a zero
// axis. Returns quat; any null pointer sets error {0x195, 0x24A120(0x80000016, axis)} (0x24A068) and returns 0.
// PS2RECOMP-QUIRK: float results round to the nearest float here, and c.lt.s follows IEEE rules (upper_fpu.h); the
// EE FPU chops (rounds toward zero) and has no NaN / Inf / denormals.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x293450, QuatToAxisAngle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the error record is built at +0
    const uint32_t quat = arg(ctx, 0), axis = arg(ctx, 1), angle = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    if (quat == 0 || axis == 0 || angle == 0)
    {
        const uint32_t record = stackFrame.at(0);
        g.st32(record, 0x195u);
        setReg(ctx, 4, 0x80000016u);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u)); // a1 / a2 still hold axis / angle
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, 0);
    }
    const float savedF20 = ctx->f[20];
    const float x = g.ldf(quat), y = g.ldf(quat + 4u), z = g.ldf(quat + 8u);
    const float yy = mul_s(y, y), zz = mul_s(z, z);
    const float length = sqrt_s(add_s(add_s(mul_s(x, x), yy), zz));
    float scale = 0.0f; // 1 / length
    ctx->f[0] = 0.0f;
    if (lt_s(0.0f, length))
    {
        ctx->f[0] = fbits(0x3F800000u);
        scale = div_s(ctx->f[0], length);
    }
    ctx->f[1] = zz;
    ctx->f[2] = yy;
    ctx->f[12] = length;
    ctx->f[13] = g.ldf(quat + 0xCu);
    ctx->f[20] = scale;
    call(rdram, ctx, runtime, 0x26CE80u);
    const float half = ctx->f[0];
    ctx->f[3] = half;
    if (lt_s(g.ldf(gp - 0x7F80u), half))
    {
        const float negScale = neg_s(scale);
        ctx->f[2] = negScale;
        g.stf(axis, mul_s(g.ldf(quat), negScale));
        g.stf(axis + 4u, mul_s(g.ldf(quat + 4u), negScale));
        ctx->f[0] = mul_s(g.ldf(quat + 8u), negScale);
        g.stf(axis + 8u, ctx->f[0]);
        ctx->f[0] = g.ldf(gp - 0x7F78u);
        ctx->f[1] = mul_s(sub_s(g.ldf(gp - 0x7F7Cu), half), ctx->f[0]);
        g.stf(angle, ctx->f[1]);
    }
    else
    {
        g.stf(axis, mul_s(g.ldf(quat), scale));
        g.stf(axis + 4u, mul_s(g.ldf(quat + 4u), scale));
        ctx->f[0] = mul_s(g.ldf(quat + 8u), scale);
        g.stf(axis + 8u, ctx->f[0]);
        ctx->f[1] = mul_s(half, g.ldf(gp - 0x7F74u));
        g.stf(angle, ctx->f[1]);
    }
    ctx->f[20] = savedF20;
    return ret(ctx, quat);
}
