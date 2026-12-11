// 0x1B4B78 StaticInit_1B4B78(init, priority): for (1, 0xFFFF): the three floats at 0x6F8690 = 1 / the floats at
// 0x69C3A0 (+0, +4, +8).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B4B78, StaticInit_1B4B78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6A0000u);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    constexpr uint32_t kSrc = 0x69C3A0u, kDst = 0x6F8690u;
    const float x = FPU_DIV_S(1.0f, g.ldf(kSrc));
    const float z = FPU_DIV_S(1.0f, g.ldf(kSrc + 8u));
    const float y = FPU_DIV_S(1.0f, g.ldf(kSrc + 4u));
    g.stf(kDst, x);
    g.stf(kDst + 8u, z);
    g.stf(kDst + 4u, y);
    ctx->f[0] = y;
    ctx->f[1] = z;
    ctx->f[2] = x;
    ctx->f[3] = g.ldf(kSrc + 4u);
    setReg(ctx, 2, kDst + 4u);
    setReg(ctx, 3, 0x700000u);
    retVoid(ctx);
}
