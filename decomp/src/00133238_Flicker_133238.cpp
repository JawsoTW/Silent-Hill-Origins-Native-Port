// 0x133238 Flicker_133238(obj, f12 dt, f13 speed): a light flicker; with no time step its six phases
// (+0x1990..+0x19A4) are reset. *0x3386A4 = dt. The phases advance by dt * speed * +0x19AC (x1, x3, x7) and * +0x19B0
// (x1, x3, x7); the products of the cosines of each three (func_26C590 (0x26C590)), made positive and times dt, give
// the brightness: func_26CFB0 (0x26CFB0)(the second * dt, +0x19B4) * +0x19B8 for the red byte (0..255, the green and
// blue bytes are its complement) and +0x19BC * (dt * (1 - +0x19A8) + the first * +0x19A8) + +0x19C0 for alpha (at
// most
// 255), packed (red 255 first) and set with func_1E4818 (0x1E4818).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x133238, Flicker_133238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    float dt = ctx->f[12];
    const float speed = ctx->f[13];
    const Frame frame(ctx, 0x60);
    const uint32_t rgba = frame.at(0), word = frame.at(0x10);
    const float zero = 0.0f;
    if (setCC(ctx, FPU_C_OLE_S(dt, zero)))
    {
        dt = zero;
        for (const uint32_t at : {0x1998u, 0x1994u, 0x1990u, 0x19A4u, 0x19A0u, 0x199Cu})
            g.stf(obj + at, zero);
    }
    ctx->f[5] = FPU_MUL_S(dt, speed);
    g.stf(0x3386A4u, dt);
    ctx->f[6] = 3.0f;
    ctx->f[4] = FPU_MUL_S(ctx->f[5], g.ldf(obj + 0x19AC));
    ctx->f[3] = 7.0f;
    ctx->f[5] = FPU_MUL_S(ctx->f[5], g.ldf(obj + 0x19B0));
    ctx->f[11] = FPU_MUL_S(ctx->f[4], ctx->f[3]);
    ctx->f[10] = FPU_MUL_S(ctx->f[5], ctx->f[6]);
    ctx->f[3] = FPU_MUL_S(ctx->f[5], ctx->f[3]);
    ctx->f[6] = FPU_MUL_S(ctx->f[4], ctx->f[6]);
    ctx->f[2] = FPU_ADD_S(g.ldf(obj + 0x1998), ctx->f[11]);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x19A0), ctx->f[10]);
    ctx->f[8] = FPU_ADD_S(g.ldf(obj + 0x1994), ctx->f[6]);
    ctx->f[1] = FPU_ADD_S(g.ldf(obj + 0x19A4), ctx->f[3]);
    g.stf(obj + 0x1998, ctx->f[2]);
    ctx->f[9] = FPU_ADD_S(g.ldf(obj + 0x1990), ctx->f[4]);
    g.stf(obj + 0x19A0, ctx->f[0]);
    ctx->f[7] = FPU_ADD_S(g.ldf(obj + 0x199C), ctx->f[5]);
    g.stf(obj + 0x19A4, ctx->f[1]);
    g.stf(obj + 0x1990, ctx->f[9]);
    g.stf(obj + 0x199C, ctx->f[7]);
    g.stf(obj + 0x1994, ctx->f[8]);
    auto cosine = [&](uint32_t at) {
        ctx->f[12] = g.ldf(obj + at);
        call(rdram, ctx, runtime, 0x26C590u);
        return ctx->f[0];
    };
    float first = cosine(0x1994);
    first = FPU_MUL_S(first, cosine(0x1998));
    first = FPU_MUL_S(first, cosine(0x1990));
    float second = cosine(0x19A0);
    second = FPU_MUL_S(second, cosine(0x19A4));
    const float last = cosine(0x199C);
    const bool negative = setCC(ctx, FPU_C_OLT_S(first, zero));
    second = FPU_MUL_S(second, last);
    if (negative)
        first = FPU_NEG_S(first);
    if (setCC(ctx, FPU_C_OLT_S(second, zero)))
        second = FPU_NEG_S(second);
    ctx->f[12] = FPU_MUL_S(second, dt);
    ctx->f[13] = g.ldf(obj + 0x19B4);
    first = FPU_MUL_S(first, dt);
    call(rdram, ctx, runtime, 0x26CFB0u);
    ctx->f[4] = g.ldf(obj + 0x19A8);
    ctx->f[1] = 1.0f;
    ctx->f[5] = FPU_MUL_S(first, ctx->f[4]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[2] = FPU_MUL_S(g.ldf(obj + 0x19B8), ctx->f[0]);
    ctx->f[1] = FPU_MUL_S(dt, ctx->f[1]);
    g.st8(rgba + 0, 0xFF);
    int32_t red = cvtWS(ctx->f[2]);
    ctx->f[4] = asFloat(static_cast<uint32_t>(red));
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[5]);
    if (red < 0)
        red = 0;
    ctx->f[3] = FPU_MUL_S(g.ldf(obj + 0x19BC), ctx->f[1]);
    if (red >= 0x100)
        red = 0xFF;
    const uint32_t rest = ~static_cast<uint32_t>(red);
    ctx->f[3] = FPU_ADD_S(ctx->f[3], g.ldf(obj + 0x19C0));
    g.st8(rgba + 2, static_cast<uint8_t>(rest));
    g.st8(rgba + 1, static_cast<uint8_t>(rest));
    int32_t alpha = cvtWS(ctx->f[3]);
    ctx->f[0] = asFloat(static_cast<uint32_t>(alpha));
    if (alpha >= 0x100)
        alpha = 0xFF;
    g.st8(rgba + 3, static_cast<uint8_t>(alpha));
    g.st32(word, g.ld32(rgba));
    setReg64(ctx, 5, 0xFFFFFFFFull); // a1: the low-word mask
    setReg64(ctx, 4, g.ld32(word)); // a0: the word, zero-extended
    call(rdram, ctx, runtime, 0x1E4818u);
    retVoid(ctx);
}
