// 0x18B5A0 AngleTo_18B5A0(obj, dir, arg): gets two direction vectors from GetAxes_18A388 (0x18A388)(obj, &forward,
// &side, arg), flattens dir (y = 0) and normalises it (length from Dot3 0x1190B0 and sqrt; left as it is when the
// length is not above 0). Returns in f0 the angle acos(dir . forward) (Acosf 0x26CC80), turned into 2pi - angle when
// dir . side is below 0, so the result runs 0..2pi.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x18B5A0, AngleTo_18B5A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t forward = frame.at(0), side = frame.at(0x10);
    setReg64(ctx, 7, reg64(ctx, 6)); // the third argument goes on as the fourth
    setReg(ctx, 5, forward);
    setReg(ctx, 6, side);
    call(rdram, ctx, runtime, 0x18A388u);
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
    const float x = mul_s(g.ldf(dir), scale), y = mul_s(g.ldf(dir + 4), scale), z = mul_s(g.ldf(dir + 8), scale);
    g.stf(dir, x);
    g.stf(dir + 4, y);
    g.stf(dir + 8, z);
    ctx->f[2] = g.ldf(forward);
    ctx->f[4] = g.ldf(forward + 4);
    ctx->f[3] = g.ldf(forward + 8);
    ctx->f[12] = add_s(add_s(mul_s(x, ctx->f[2]), mul_s(y, ctx->f[4])), mul_s(z, ctx->f[3]));
    ctx->f[0] = mul_s(y, ctx->f[4]);
    ctx->f[1] = mul_s(z, ctx->f[3]);
    call(rdram, ctx, runtime, 0x26CC80u);
    float angle = ctx->f[0];
    const float sx = g.ldf(side), sy = g.ldf(side + 4);
    ctx->f[2] = mul_s(g.ldf(dir + 4), sy);
    const float px = mul_s(g.ldf(dir), sx);
    ctx->f[3] = g.ldf(side + 8);
    ctx->f[4] = 0.0f;
    const float pz = mul_s(g.ldf(dir + 8), ctx->f[3]);
    ctx->f[1] = add_s(add_s(px, ctx->f[2]), pz);
    if (lt_s(ctx->f[1], 0.0f))
        angle = sub_s(fbits(0x40C90FDBu), angle); // 2pi
    ctx->f[5] = angle;
    ctx->f[0] = angle;
    retVoid(ctx);
}
