// 0x1B2AC8 Countdown_1B2AC8(obj, dt f12): a running timer (+0x230 >= 0) drops by dt; when it goes below 0: +0x234 = 0,
// with +0x228 set obj leaves the lists at 0x6F8918 and 0x6F8910 (0x1FEC30), then +0x23C = -1, +0x230 = -1.0f and
// +0x228 = 0. Then state +0x228 1 runs 0x1B1AF8(obj, dt) and 2 runs 0x1B1E60(obj, dt).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B2AC8, Countdown_1B2AC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    float t = g.ldf(obj + 0x230u);
    ctx->f[0] = t;
    if (FPU_C_OLE_S(0.0f, t))
    {
        t = FPU_SUB_S(t, dt);
        ctx->f[0] = t;
        g.stf(obj + 0x230u, t);
        if (FPU_C_OLT_S(t, 0.0f))
        {
            g.st32(obj + 0x234u, 0);
            setReg(ctx, 2, g.ld32(obj + 0x228u));
            if (g.ld32(obj + 0x228u) != 0)
            {
                call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8918u});
                call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8910u});
                g.st32(obj + 0x228u, 0);
            }
            ctx->f[0] = -1.0f;
            setReg(ctx, 2, 0xFFFFFFFFu);
            g.st32(obj + 0x23Cu, 0xFFFFFFFFu);
            g.stf(obj + 0x230u, -1.0f);
            g.st32(obj + 0x228u, 0);
        }
    }
    const uint32_t state = g.ld32(obj + 0x228u);
    setReg(ctx, 3, state);
    setReg(ctx, 2, 2);
    ctx->f[12] = dt;
    if (state == 1)
        call(rdram, ctx, runtime, 0x1B1AF8u, {obj});
    else if (state == 2)
        call(rdram, ctx, runtime, 0x1B1E60u, {obj});
    retVoid(ctx);
}
