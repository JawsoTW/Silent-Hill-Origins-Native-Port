// 0x1DA998 ScaleAspect_225158(wide, out, x f12, t f13): w = wide ? x * 1.3333330 : x * ((t + 1) * 0.5 / 3 + 1);
// h = w / (wide ? 1.7777778 : 1.3333334); when both are above 0, 0x225158(out, &{w, h}) with the pair on the stack.
// (0x20-byte frame: {w, h} at +0, return address +0x10.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1DA998, ScaleAspect_225158, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto bitsf = [](uint32_t b) { float v; std::memcpy(&v, &b, 4); return v; };
    const uint64_t wide = reg64(ctx, 4), out = reg64(ctx, 5);
    const float x = ctx->f[12];
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), x);
    g.st32(f.at(4), 0);
    float w, aspect;
    if (wide != 0)
    {
        aspect = bitsf(0x3FE38E39u);
        w = FPU_MUL_S(x, bitsf(0x3FAAAAA8u));
    }
    else
    {
        const float k = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(FPU_ADD_S(ctx->f[13], 1.0f), 0.5f), bitsf(0x3EAAAAABu)), 1.0f);
        ctx->f[1] = 0.5f;
        ctx->f[2] = bitsf(0x3EAAAAABu);
        aspect = bitsf(0x3FAAAAABu);
        w = FPU_MUL_S(x, k);
    }
    g.stf(f.at(0), w);
    w = g.ldf(f.at(0));
    const float h = FPU_DIV_S(w, aspect);
    ctx->f[0] = w;
    ctx->f[1] = h;
    ctx->f[2] = 0.0f;
    ctx->f[3] = aspect;
    g.stf(f.at(4), h);
    if (!FPU_C_OLT_S(0.0f, w))
        return retVoid(ctx);
    setReg64(ctx, 4, out);
    if (!FPU_C_OLT_S(0.0f, h))
        return retVoid(ctx);
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x225158u);
    retVoid(ctx);
}
