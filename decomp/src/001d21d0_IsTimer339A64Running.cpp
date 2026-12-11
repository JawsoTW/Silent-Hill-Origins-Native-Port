// 0x1D21D0 IsTimer339A64Running(): 1 if the word at 0x339B18 is set and the float at 0x339A64 is > -1.0, else 0
// (f0 = that float when it was read).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, Inf is Inf); the EE
// FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1D21D0, IsTimer339A64Running, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t result = 0;
    if (g.ld32(0x339B18u) != 0)
    {
        const float t = g.ldf(0x339A64u);
        ctx->f[1] = -1.0f;
        ctx->f[0] = t;
        if (setCC(ctx, FPU_C_LT_S(-1.0f, t)))
            result = 1;
    }
    ret(ctx, result);
}
