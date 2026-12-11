// 0x1A5758 Compare_1A5758(x f12): f = 0x1A5828(); 2 when x < f, 1 when f < -x, else 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A5758, Compare_1A5758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const float x = ctx->f[12];
    call(rdram, ctx, runtime, 0x1A5828u, {});
    const float f = ctx->f[0];
    ctx->f[1] = f;
    uint32_t r = 0;
    if (FPU_C_OLT_S(x, f))
        r = 2;
    else
    {
        ctx->f[0] = -x;
        if (FPU_C_OLT_S(f, -x))
            r = 1;
    }
    ret(ctx, r);
}
