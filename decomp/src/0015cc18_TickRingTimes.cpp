// 0x15CC18 TickRingTimes(obj): r = obj->+0x20, a ring {entries +0 (0x14 bytes, a float time at +4),
// +8 filled, +0xC next slot, +0x18 size}: for i = 0 .. filled - 1 (newest first: slot next - 1 - i, wrapping) the
// time goes down by obj->+0x44 and stops at 0; obj->+0x38 = 1 when none is still above 0; returns 1
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x15CC18, TickRingTimes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(g.ld32(g.ld32(obj + 0x20) + 8));
    bool anyLeft = false;
    float f0 = ctx->f[0];
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t r = g.ld32(obj + 0x20);
        const int32_t filled = static_cast<int32_t>(g.ld32(r + 8)), next = static_cast<int32_t>(g.ld32(r + 0xC));
        int32_t k = i < filled ? i : filled - 1;
        if (next < k + 1)
            k = (next - 1) - (k - static_cast<int32_t>(g.ld32(r + 0x18)));
        else
            k = (next - 1) - k;
        const uint32_t base = g.ld32(r);
        if (!(k < static_cast<int32_t>(g.ld32(r + 8))))
            k = 0;
        const float step = g.ldf(obj + 0x44);
        const uint32_t e = base + static_cast<uint32_t>(k) * 0x14u;
        f0 = FPU_SUB_S(g.ldf(e + 4), step);
        g.stf(e + 4, f0);
        if (setCC(ctx, FPU_C_LT_S(0.0f, f0)))
            anyLeft = true;
        else if (setCC(ctx, FPU_C_LT_S(f0, 0.0f)))
            g.stf(e + 4, 0.0f);
    }
    if (!anyLeft)
        g.st32(obj + 0x38, 1);
    ctx->f[0] = f0;
    ret(ctx, 1);
}
