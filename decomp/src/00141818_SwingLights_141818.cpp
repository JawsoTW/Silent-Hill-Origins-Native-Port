// 0x141818 SwingLights_141818(f12): every light on the list *0x338468 (next +0xB4) with +0xD0 and +0xD4 set
// moves its phase +0xDC by +0xD8 * f12 (back to 0 past 200) and its level +0xB0 = (sin-like func_26C590
// (0x26C590)(phase *
// 3.19712) times func_26C590(phase * 3.31720) + 1) * 0.5. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x141818, SwingLights_141818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float step = ctx->f[12];
    uint32_t node = g.ld32(0x338468u);
    if (node == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const float limit = 200.0f, rateA = asFloat(0x404C9D49u), rateB = asFloat(0x40544D01u);
    uint32_t v0 = 0;
    do
    {
        v0 = g.ld32(node + 0xD0);
        if (v0 != 0)
            v0 = g.ld32(node + 0xD4);
        if (v0 != 0)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(node + 0xD8), step);
            ctx->f[1] = FPU_ADD_S(g.ldf(node + 0xDC), ctx->f[0]);
            const bool wrap = setCC(ctx, FPU_C_OLT_S(limit, ctx->f[1]));
            g.stf(node + 0xDC, ctx->f[1]);
            if (wrap)
                g.st32(node + 0xDC, 0);
            ctx->f[12] = FPU_MUL_S(g.ldf(node + 0xDC), rateA);
            call(rdram, ctx, runtime, 0x26C590u);
            float level = ctx->f[0];
            ctx->f[12] = FPU_MUL_S(g.ldf(node + 0xDC), rateB);
            v0 = call(rdram, ctx, runtime, 0x26C590u);
            level = FPU_MUL_S(level, ctx->f[0]);
            level = FPU_ADD_S(level, 1.0f);
            level = FPU_MUL_S(level, 0.5f);
            g.stf(node + 0xB0, level);
        }
        node = g.ld32(node + 0xB4);
    } while (node != 0);
    ret(ctx, v0);
}
