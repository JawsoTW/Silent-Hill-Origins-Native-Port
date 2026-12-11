// 0x1C1670 ClampView_1C1670(obj): the view {x +0x2E4, y +0x2E8} is held inside the screen: y at least 224 and at most
// (+0xC - 224) / k (k = 0.642857 when (*0x33830C)+0x198 is set, else 0.857143), x at most +8 - 256 and at least 256;
// both are then cut to whole numbers.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C1670, ClampView_1C1670, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, obj);
    if (FPU_C_OLT_S(g.ldf(obj + 0x2E8u), 224.0f))
        g.stf(obj + 0x2E8u, 224.0f);
    const uint32_t game = g.ld32(0x33830Cu);
    setReg(ctx, 3, game);
    setReg(ctx, 4, g.ld32(game + 0x198u));
    const float k = g.ld32(game + 0x198u) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
    const float ymax = FPU_DIV_S(FPU_SUB_S(g.ldf(obj + 0xCu), 224.0f), k);
    if (FPU_C_OLT_S(ymax, g.ldf(obj + 0x2E8u)))
        g.stf(obj + 0x2E8u, ymax);
    const float xmax = FPU_SUB_S(g.ldf(obj + 8u), 256.0f);
    if (FPU_C_OLT_S(xmax, g.ldf(obj + 0x2E4u)))
        g.stf(obj + 0x2E4u, xmax);
    if (FPU_C_OLT_S(g.ldf(obj + 0x2E4u), 256.0f))
        g.stf(obj + 0x2E4u, 256.0f);
    const int32_t x = cvtWS(g.ldf(obj + 0x2E4u)), y = cvtWS(g.ldf(obj + 0x2E8u));
    setReg(ctx, 2, static_cast<uint32_t>(x));
    setReg(ctx, 3, static_cast<uint32_t>(y));
    ctx->f[0] = static_cast<float>(x);
    ctx->f[1] = static_cast<float>(y);
    g.stf(obj + 0x2E4u, ctx->f[0]);
    g.stf(obj + 0x2E8u, ctx->f[1]);
    retVoid(ctx);
}
