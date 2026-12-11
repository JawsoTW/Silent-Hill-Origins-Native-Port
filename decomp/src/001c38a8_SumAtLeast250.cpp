// 0x1C38A8 SumAtLeast250(obj, from): total = float obj+4, plus float obj+0x284 for each slot i = from..26 (slots
// 0x34 bytes apart: state word at obj + 0x294 + i * 0x34, flag word 0x2C after it) whose state is 0, or 1 with a
// non-zero flag. Returns 1 if total >= 250, else 0 (from compared as the whole register at first).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C38A8, SumAtLeast250, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    float total = g.ldf(obj + 4u);
    int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    if (i < 27)
    {
        uint32_t p = arg(ctx, 1) * 0x34u + 0x2C0u + obj;
        do
        {
            const uint32_t st = g.ld32(p - 0x2Cu);
            if (st == 0 || (st == 1 && g.ld32(p) != 0))
            {
                const float add = g.ldf(obj + 0x284u);
                ctx->f[0] = add;
                total = FPU_ADD_S(total, add);
            }
            i = static_cast<int64_t>(sext(static_cast<uint32_t>(i) + 1u));
            p += 0x34u;
        } while (i < 27);
    }
    ctx->f[1] = total;
    ctx->f[0] = 250.0f;
    ret(ctx, FPU_C_OLT_S(total, 250.0f) ? 0u : 1u);
}
