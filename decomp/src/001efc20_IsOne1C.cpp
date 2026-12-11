// 0x1EFC20 IsOne1C(obj): 1 when the float at obj+0x1C equals 1.0, else 0 (1.0 is left in f0).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.eq.s does (NaN never equal, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1EFC20, IsOne1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float v = g.ldf(arg(ctx, 0) + 0x1Cu);
    const float one = asFloat(0x3F800000u);
    ctx->f[1] = v;
    ctx->f[0] = one;
    ret(ctx, FPU_C_EQ_S(v, one) ? 1u : 0u);
}
