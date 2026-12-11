// 0x257550 RpLightSetConeAngle(light, angle in f12) (RenderWare): angles below 0 or above pi (0x40490FDB) return
// NULL. Otherwise the light's cone value (+0x28) becomes -cos(angle), worked out in double precision as the game
// does (0x1F8150 float to double, 0x26BE20 cos, 0x1F7E60 double to float); returns light.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x257550, RpLightSetConeAngle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t light = reg64(ctx, 4);
    const float angle = ctx->f[12];
    ctx->f[0] = 0.0f;
    if (lt_s(angle, 0.0f))
        return ret(ctx, 0);
    const float pi = fbits(0x40490FDBu);
    ctx->f[0] = pi;
    setReg(ctx, 1, 0x40490FDBu);
    if (lt_s(pi, angle))
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x1F8150u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x26BE20u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F7E60u);
    ctx->f[0] = neg_s(ctx->f[0]);
    g.stf(static_cast<uint32_t>(light) + 0x28u, ctx->f[0]);
    setReg64(ctx, 2, light);
    ctx->pc = reg(ctx, 31);
}
