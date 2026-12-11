// 0x1B3680 DampFloats4_1B22E8(a, b, c, d): *a and *c scaled by 0.5626 (0x3F100901) when 0x1B22E8(a, b, c, d) is
// non-zero, else *a = (*a - 114.0) * 0.7507 (0x3F40300C) and *c *= 0.7507; then *b and *d *= 0.875.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B3680, DampFloats4_1B22E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto bitsf = [](uint32_t b) { float v; std::memcpy(&v, &b, 4); return v; };
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    call(rdram, ctx, runtime, 0x1B22E8u);
    if (reg64(ctx, 2) != 0)
    {
        const float k = bitsf(0x3F100901u);
        g.stf(a, FPU_MUL_S(g.ldf(a), k));
        const float z = FPU_MUL_S(g.ldf(c), k);
        ctx->f[1] = z;
        g.stf(c, z);
    }
    else
    {
        const float k = bitsf(0x3F40300Cu);
        const float x = FPU_MUL_S(FPU_SUB_S(g.ldf(a), 114.0f), k);
        ctx->f[1] = x;
        g.stf(a, x);
        g.stf(c, FPU_MUL_S(g.ldf(c), k));
    }
    const float y = FPU_MUL_S(g.ldf(b), 0.875f);
    ctx->f[0] = y;
    g.stf(b, y);
    const float w = FPU_MUL_S(g.ldf(d), 0.875f);
    ctx->f[1] = w;
    ctx->f[2] = 0.875f;
    g.stf(d, w);
    retVoid(ctx);
}
