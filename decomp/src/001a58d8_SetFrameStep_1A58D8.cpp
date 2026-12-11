// 0x1A58D8 SetFrameStep_1A58D8(enable, key): for key 0xFFFF and a non-zero enable, sets 0x6F81A8 = 1 / *0x3390C8
// (the frame time). Returns 0xFFFF for another key, else 0x340000 (as the address setup leaves v0). The function
// list runs this entry on into the next functions; only this first function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A58D8, SetFrameStep_1A58D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enable = arg(ctx, 0), key = arg(ctx, 1);
    if (key != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (enable != 0)
    {
        const float step = FPU_DIV_S(1.0f, g.ldf(0x3390C8u));
        ctx->f[0] = step;
        g.stf(0x6F81A8u, step);
    }
    ret(ctx, 0x340000u);
}
