// 0x1B3EE0 ScaleScreenPoints4(points): nothing for a null pointer (whole register); else for 4 points {x, y} 0x40
// bytes apart: x = 0x1B22E8() ? x * 512 / 910 : (x - 114) * 512 / 682, y = y * 448 / 512 (both read before the
// call). 0x1B22E8 gets whatever is left in a0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B3EE0, ScaleScreenPoints4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p64 = reg64(ctx, 4);
    if (p64 == 0)
        return retVoid(ctx);
    uint32_t p = static_cast<uint32_t>(p64);
    for (uint32_t k = 0; k < 4; ++k, p += 0x40u)
    {
        const float x = g.ldf(p), y = g.ldf(p + 4u);
        call(rdram, ctx, runtime, 0x1B22E8u);
        float nx;
        if (reg64(ctx, 2) != 0)
            nx = FPU_DIV_S(FPU_MUL_S(x, 512.0f), 910.0f);
        else
            nx = FPU_DIV_S(FPU_MUL_S(FPU_SUB_S(x, 114.0f), 512.0f), 682.0f);
        const float y448 = FPU_MUL_S(y, 448.0f);
        g.stf(p, nx);
        const float ny = FPU_MUL_S(y448, 1.0f / 512.0f);
        ctx->f[0] = y448;
        g.stf(p + 4u, ny);
    }
    ret(ctx, 0);
}
