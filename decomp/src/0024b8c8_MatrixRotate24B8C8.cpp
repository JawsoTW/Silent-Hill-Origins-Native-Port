// 0x24B8C8 MatrixRotate24B8C8(matrix, axis, angle, combine) (RwMatrixRotate): normalizes the axis (1 / length,
// left as it is when its length is 0 or less) into a vector on the stack, takes the angle from degrees to radians
// and has 0x24B710 (matrix, unit axis, combine, 1 - cos, sin) do the rotation, sin and cos going through the
// soft-double sin / cos (0x26BF28 / 0x26BE20, float to double 0x1F8150, back 0x1F7E60). Gives the matrix.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x24B8C8, MatrixRotate24B8C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    // the game's own frame holds what its prologue saved (0x24B710 gets a pointer into it)
    g.stf(frame.at(0x48), savedF21);
    g.stf(frame.at(0x40), savedF20);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t matrix = arg(ctx, 0), axis = arg(ctx, 1), combine = arg(ctx, 2);
    const float radians = mul_s(farg(ctx, 0), fbits(0x3C8EFA35u)); // pi / 180
    const float x = g.ldf(axis), y = g.ldf(axis + 4u), z = g.ldf(axis + 8u);
    const float length = sqrt_s(add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    const float scale = lt_s(0.0f, length) ? div_s(1.0f, length) : length;
    const uint32_t unit = frame.at(0);
    ctx->f[0] = mul_s(g.ldf(axis + 8u), scale);
    ctx->f[1] = mul_s(g.ldf(axis), scale);
    ctx->f[2] = mul_s(g.ldf(axis + 4u), scale);
    ctx->f[3] = scale;
    g.stf(unit + 8u, ctx->f[0]);
    g.stf(unit, ctx->f[1]);
    g.stf(unit + 4u, ctx->f[2]);
    ctx->f[21] = radians;
    // one soft-double trig call: float to double, the function, double back to float (in f0)
    auto trig = [&](uint32_t fn)
    {
        ctx->f[12] = radians;
        call(rdram, ctx, runtime, 0x1F8150u, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, fn, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        return ctx->f[0];
    };
    const float sine = trig(0x26BF28u);
    ctx->f[20] = sine;
    const float cosine = trig(0x26BE20u);
    ctx->f[12] = sub_s(1.0f, cosine);
    ctx->f[13] = sine;
    call(rdram, ctx, runtime, 0x24B710u, {matrix, unit, combine});
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, matrix);
}
