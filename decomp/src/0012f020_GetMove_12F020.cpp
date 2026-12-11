// 0x12F020 GetMove_12F020(obj, outX, outZ, outLen): all three start at 0; unless +0x1BB0 is set, the messages
// +0x1630 and +0x1638 are asked (func_1FF460 (0x1FF460), answer in the second word) and their non-zero answers go to
// *outZ
// and *outX; func_137650 (0x137650)(obj, outX, outZ); *outLen = the length sqrt(x*x + z*z) (also stored before the
// root).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12F020, GetMove_12F020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), outX = arg(ctx, 1), outZ = arg(ctx, 2), outLen = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    const uint32_t askA = frame.at(0), askB = frame.at(0x10);
    ctx->f[0] = 0.0f;
    g.stf(outZ, ctx->f[0]);
    g.stf(outX, ctx->f[0]);
    g.stf(outLen, ctx->f[0]);
    const uint32_t busy = g.ld32(obj + 0x1BB0);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    for (const uint32_t m : {askA, askB})
    {
        const uint32_t to = g.ld32(obj + (m == askA ? 0x1630 : 0x1638));
        g.st32(m, to);
        g.st32(m + 4, 0);
        if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {m});
    }
    ctx->f[0] = g.ldf(askA + 4);
    if (g.ld32(askA + 4) != 0)
        g.stf(outZ, ctx->f[0]);
    ctx->f[0] = g.ldf(askB + 4);
    if (g.ld32(askB + 4) != 0)
        g.stf(outX, ctx->f[0]);
    const uint32_t v0 = call(rdram, ctx, runtime, 0x137650u, {obj, outX, outZ});
    ctx->f[0] = FPU_MUL_S(g.ldf(outX), g.ldf(outX));
    ctx->f[1] = FPU_MUL_S(g.ldf(outZ), g.ldf(outZ));
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    g.stf(outLen, ctx->f[0]);
    ctx->f[0] = FPU_SQRT_S(ctx->f[0]);
    g.stf(outLen, ctx->f[0]);
    ret(ctx, v0);
}
