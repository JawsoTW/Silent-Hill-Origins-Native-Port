// 0x22B648 ScaleXZ(v): v.x *= 0.50937 (0x3F02660D) and v.z *= 0.19421 (0x3E46DE6B), both read first. f0 = new x.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x22B648, ScaleXZ, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float x = g.ldf(v), z = g.ldf(v + 8);
    const float nx = mul_s(x, fbits(0x3F02660Du)), nz = mul_s(z, fbits(0x3E46DE6Bu));
    g.stf(v, nx);
    g.stf(v + 8, nz);
    ctx->f[0] = nx;
    retVoid(ctx);
}
