// 0x1EF8E0 HasNonZero10_6B4120(): 0 when the word at 0x33E850 is set, when there is no object at 0x6B4120, or when
// (word at 0x33830C)+0xC is 0; otherwise 1 when the object's float +0x10 is not 0.0.
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.eq.s does (NaN never equal, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1EF8E0, HasNonZero10_6B4120, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x33E850u) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = g.ld32(0x6B4120u);
    if (obj == 0 || g.ld32(g.ld32(0x33830Cu) + 0xCu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const float v = g.ldf(obj + 0x10u);
    ctx->f[1] = v;
    ctx->f[0] = 0.0f;
    ret(ctx, FPU_C_EQ_S(v, 0.0f) ? 0u : 1u);
}
