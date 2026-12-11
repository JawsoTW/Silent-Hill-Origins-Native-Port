// 0x1B3490 RotateQuad_1B3490(points, squash, f12 angle, f13 cx, f14 cy): turns the four 0x40-byte points by angle
// (0x26C3A0 = cos, 0x26C590 = sin, called again for each part) about (cx, cy); a centre of 0 or less is taken from
// the points (x of points 0 and 2, y of points 0 and 1). With squash set the turned offset is also squeezed: x by
// 0.5626 when 0x1B22E8() says so, else (x - 114) * 0.7507, and y by 0.875.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B3490, RotateQuad_1B3490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t point = arg(ctx, 0);
    const uint32_t squash = arg(ctx, 1);
    const float angle = ctx->f[12];
    Frame f(ctx, 0xC0);
    const uint32_t dyAt = f.at(0), oneAt = f.at(4u);
    const float cx = FPU_C_OLT_S(0.0f, ctx->f[13]) ? ctx->f[13] : FPU_MUL_S(FPU_ADD_S(g.ldf(point), g.ldf(point + 0x80u)), 0.5f);
    const float cy = FPU_C_OLT_S(0.0f, ctx->f[14]) ? ctx->f[14] : FPU_MUL_S(FPU_ADD_S(g.ldf(point + 4u), g.ldf(point + 0x44u)), 0.5f);
    auto trig = [&](uint32_t fn)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, fn, {});
        return ctx->f[0];
    };
    for (uint32_t k = 0; k < 4; ++k, point += 0x40u)
    {
        const float dx = FPU_SUB_S(g.ldf(point), cx);
        g.stf(dyAt, FPU_SUB_S(g.ldf(point + 4u), cy));
        float x = FPU_MUL_S(dx, trig(0x26C3A0u));
        const float sin1 = trig(0x26C590u);
        x = FPU_ADD_S(x, FPU_MUL_S(g.ldf(dyAt), FPU_NEG_S(sin1)));
        float y = FPU_MUL_S(dx, trig(0x26C590u));
        const float cos2 = trig(0x26C3A0u);
        ctx->f[1] = FPU_MUL_S(g.ldf(dyAt), cos2);
        y = FPU_ADD_S(y, ctx->f[1]);
        g.stf(dyAt, y);
        if (squash != 0)
        {
            g.stf(oneAt, 1.0f);
            if (call(rdram, ctx, runtime, 0x1B22E8u, {}) != 0)
                x = FPU_MUL_S(x, asFloat(0x3F100901u));
            else
            {
                ctx->f[0] = 114.0f;
                x = FPU_MUL_S(FPU_SUB_S(x, 114.0f), asFloat(0x3F40300Cu));
            }
            g.stf(dyAt, FPU_MUL_S(g.ldf(dyAt), 0.875f));
            ctx->f[1] = FPU_MUL_S(g.ldf(oneAt), 0.875f);
            g.stf(oneAt, ctx->f[1]);
        }
        x = FPU_ADD_S(x, cx);
        ctx->f[0] = FPU_ADD_S(g.ldf(dyAt), cy);
        g.stf(point, x);
        g.stf(point + 4u, ctx->f[0]);
        g.stf(dyAt, ctx->f[0]);
    }
    retVoid(ctx); // v0 keeps the last callee's value
}
