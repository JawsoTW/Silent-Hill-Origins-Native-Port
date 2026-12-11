// 0x183F20 UpdateFov_183F20(cam): when the source +0xB0 has a new value at +0x38 (not equal to the one kept at
// cam+0xB4), the view angle is worked out from it: func_26C020 (0x26C020)(17.996 / value) doubled, times 57.2958
// (degrees) and divided by 4/3, kept in 2.5..130, and passed to func_111B18 (0x111B18)(cam, angle f12); then the value
// is kept at +0xB4.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x183F20, UpdateFov_183F20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t camWhole = reg64(ctx, 4);
    const uint32_t cam = static_cast<uint32_t>(camWhole);
    const Frame frame(ctx, 0x30);
    const uint32_t source = g.ld32(cam + 0xB0);
    if (source == 0)
        return ret(ctx, 0u);
    const float value = g.ldf(source + 0x38);
    ctx->f[0] = g.ldf(cam + 0xB4);
    if (setCC(ctx, eq_s(value, ctx->f[0])))
        return ret(ctx, source);
    ctx->f[12] = div_s(fbits(0x418FF79Bu), value);
    call(rdram, ctx, runtime, 0x26C020u);
    float angle = add_s(ctx->f[0], ctx->f[0]);
    ctx->f[1] = fbits(0x3FAAAAA8u);
    ctx->f[0] = fbits(0x42652EE0u);
    ctx->f[2] = 2.5f;
    angle = div_s(mul_s(angle, ctx->f[0]), ctx->f[1]);
    if (setCC(ctx, lt_s(angle, 2.5f)))
        angle = 2.5f;
    ctx->f[0] = 130.0f;
    if (setCC(ctx, lt_s(130.0f, angle)))
        angle = 130.0f;
    ctx->f[12] = angle;
    setReg64(ctx, 4, camWhole);
    call(rdram, ctx, runtime, 0x111B18u);
    g.stf(cam + 0xB4, value);
    retVoid(ctx);
}
