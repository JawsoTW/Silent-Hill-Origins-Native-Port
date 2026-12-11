// 0x231570 SetColorRange(wide): unless the word at 0x6B3F20 is set (then returns 0): the word at gp-0x7B34 = 0x20
// and the float at 0x730FE0 = 16777215 (0x4B7FFFFF) when wide, else 0x10 and 65535 (0x477FFF00). Returns 1; f0 =
// the float.
#include "upper_fpu.h"

PS2X_DECOMP(0x231570, SetColorRange, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6B3F20u) != 0)
        return ret(ctx, 0);
    const bool wide = reg64(ctx, 4) != 0;
    const float f = wide ? fbits(0x4B7FFFFFu) : fbits(0x477FFF00u);
    ctx->f[0] = f;
    g.st32(reg(ctx, 28) - 0x7B34u, wide ? 0x20 : 0x10);
    g.stf(0x730FE0u, f);
    ret(ctx, 1);
}
