// 0x1B4198 FadeColor_1B4198(t, from, to, out, f12 = step, f13 = end, f14 = scale): *t += step, stopping at end (then
// it returns 0, otherwise 1); each byte of the colour out = from + (int)((to - from) * *t * scale).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B4198, FadeColor_1B4198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), out = arg(ctx, 3);
    const float end = ctx->f[13], scale = ctx->f[14];
    const float now = FPU_ADD_S(g.ldf(t), ctx->f[12]);
    g.stf(t, now);
    uint32_t running = 1;
    if (FPU_C_OLE_S(end, now))
    {
        g.stf(t, end);
        running = 0;
    }
    int32_t step = 0;
    for (uint32_t c = 0; c < 4; ++c)
    {
        const uint32_t a = (from >> (c * 8u)) & 0xFFu, b = (to >> (c * 8u)) & 0xFFu;
        const float d = static_cast<float>(static_cast<int32_t>(b - a));
        step = cvtWS(FPU_MUL_S(FPU_MUL_S(d, g.ldf(t)), scale));
        g.st8(out + c, static_cast<uint8_t>(a + static_cast<uint32_t>(step)));
    }
    ctx->f[0] = asFloat(static_cast<uint32_t>(step));
    setReg(ctx, 3, static_cast<uint32_t>(step));
    ret(ctx, running);
}
