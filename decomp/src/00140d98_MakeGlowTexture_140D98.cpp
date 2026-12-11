// 0x140D98 MakeGlowTexture_140D98(): once (*0x33842C), a 32 x 32 texture (func_2286C0 (0x2286C0)(32, 32, 32,
// 0x504), locked with func_2287C8 (0x2287C8)) is filled with grey levels 255 * cos(pi * min(r, 1))^3, r the distance
// from
// the centre (1 at the edges, sqrtf as the game inlines it, with func_26D4B8 (0x26D4B8) for a NaN); then func_2282C0
// (0x2282C0) and *0x338430 = func_22AD40 (0x22AD40). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x140D98, MakeGlowTexture_140D98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t v0 = g.ld32(0x33842Cu);
    setReg(ctx, 3, 0x340000u);
    if (v0 != 0)
    {
        ret(ctx, v0);
        return;
    }
    const float step = 0.03125f, one = 1.0f, pi = asFloat(0x40490FD0u), full = 255.0f;
    const uint32_t texture = call(rdram, ctx, runtime, 0x2286C0u, {0x20, 0x20, 0x20, 0x504});
    g.st32(0x33842Cu, texture);
    uint32_t pixel = call(rdram, ctx, runtime, 0x2287C8u, {texture, 0, 1});
    for (int32_t row = 0; row < 0x20; ++row)
    {
        ctx->f[0] = FPU_MUL_S(FPU_CVT_S_W(row), step);
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[0]);
        ctx->f[0] = FPU_SUB_S(ctx->f[0], one);
        const float yy = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        for (int32_t col = 0; col < 0x20; ++col, pixel += 4)
        {
            ctx->f[0] = FPU_MUL_S(FPU_CVT_S_W(col), step);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[0]);
            ctx->f[0] = FPU_SUB_S(ctx->f[0], one);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
            ctx->f[12] = FPU_ADD_S(ctx->f[0], yy);
            ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
            if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
                call(rdram, ctx, runtime, 0x26D4B8u);
            if (setCC(ctx, FPU_C_OLT_S(one, ctx->f[0])))
                ctx->f[0] = one;
            ctx->f[12] = FPU_MUL_S(ctx->f[0], pi);
            call(rdram, ctx, runtime, 0x26C590u);
            ctx->f[1] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], full);
            const int32_t level = cvtWS(ctx->f[1]);
            ctx->f[0] = asFloat(static_cast<uint32_t>(level));
            for (const uint32_t at : {2u, 3u, 0u, 1u})
                g.st8(pixel + at, static_cast<uint8_t>(level));
        }
    }
    call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(0x33842Cu)});
    v0 = call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(0x33842Cu)});
    setReg(ctx, 3, 0x340000u);
    g.st32(0x338430u, v0);
    ret(ctx, v0);
}
