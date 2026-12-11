// 0x1A54B8 Normal2D_1A54B8(seg): seg = {a.x, a.y, b.x, b.y, n.x, n.y, flag}; the direction b - a goes to n and is
// scaled to unit length (zero stays zero; a NaN length goes through the math library's sqrtf 0x26D4B8), then n is
// turned a quarter (n = (n.y, -n.x)) and flag = 1. Returns 1, f0 = -n.x before the turn.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A54B8, Normal2D_1A54B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t seg = arg(ctx, 0);
    const float dx = FPU_SUB_S(g.ldf(seg + 8u), g.ldf(seg));
    const float dy = FPU_SUB_S(g.ldf(seg + 0xCu), g.ldf(seg + 4u));
    g.stf(seg + 0x10u, dx);
    g.stf(seg + 0x14u, dy);
    const float len2 = FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy));
    ctx->f[12] = len2;
    if (FPU_C_EQ_S(len2, 0.0f))
    {
        g.stf(seg + 0x10u, 0.0f);
        g.stf(seg + 0x14u, 0.0f);
    }
    else
    {
        float len = FPU_SQRT_S(len2);
        if (!FPU_C_EQ_S(len, len))
        {
            ctx->f[0] = len;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            len = ctx->f[0];
        }
        const float inv = FPU_DIV_S(1.0f, len);
        g.stf(seg + 0x10u, FPU_MUL_S(g.ldf(seg + 0x10u), inv));
        g.stf(seg + 0x14u, FPU_MUL_S(g.ldf(seg + 0x14u), inv));
    }
    const float nx = FPU_NEG_S(g.ldf(seg + 0x10u));
    const float ny = g.ldf(seg + 0x14u);
    g.st32(seg + 0x18u, 1);
    g.stf(seg + 0x10u, ny);
    g.stf(seg + 0x14u, nx);
    ctx->f[0] = nx;
    ret(ctx, 1);
}
