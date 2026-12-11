// 0x1CC198 SetLampLevel_1CC198(obj, i, level, useStored): sets lamp i (0x1C-byte entries at +0x2C4): +0x2C4 = 0,
// +0x2DC = 1, scale +0x2CC = level% * 1.2 (the stored level at +0x274 + i*4 when useStored), +0x2C8 = 1 / scale,
// and the angles: with useStored, +0x2D0 = +0x2D8 = stored% * 272 - 136 and +0x2D4 = -136; otherwise +0x2D0 =
// +0x2D8 = (stored - level)% * 272 - 136 and +0x2D4 = stored% * 272 - 136. Returns the entry address.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1CC198, SetLampLevel_1CC198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1), level = arg(ctx, 2), useStored = arg(ctx, 3);
    const uint32_t lamp = obj + i * 0x1Cu;
    const int32_t stored = static_cast<int32_t>(g.ld32(obj + 0x274u + i * 4u));
    auto percentOf = [](int32_t v) { return FPU_DIV_S(static_cast<float>(v), 100.0f); };
    g.st32(lamp + 0x2C4u, 0);
    g.st32(lamp + 0x2DCu, 1);
    const float scale = FPU_MUL_S(percentOf(useStored ? stored : static_cast<int32_t>(level)), 1.2f);
    g.stf(lamp + 0x2CCu, scale);
    g.stf(lamp + 0x2C8u, FPU_DIV_S(1.0f, g.ldf(lamp + 0x2CCu)));
    float angle;
    if (useStored)
    {
        angle = FPU_SUB_S(FPU_MUL_S(percentOf(stored), 272.0f), 136.0f);
        g.stf(lamp + 0x2D0u, angle);
        g.stf(lamp + 0x2D8u, angle);
        angle = -136.0f;
    }
    else
    {
        angle = FPU_SUB_S(FPU_MUL_S(percentOf(stored - static_cast<int32_t>(level)), 272.0f), 136.0f);
        g.stf(lamp + 0x2D0u, angle);
        g.stf(lamp + 0x2D8u, angle);
        angle = FPU_SUB_S(FPU_MUL_S(percentOf(static_cast<int32_t>(g.ld32(obj + 0x274u + i * 4u))), 272.0f), 136.0f);
    }
    g.stf(lamp + 0x2D4u, angle);
    ctx->f[0] = angle;
    ret(ctx, lamp);
}
