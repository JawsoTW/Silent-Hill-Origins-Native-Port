// 0x1DBC78 Call255168WithClampedScale(obj, x f12): for a non-null obj (whole register): s = x, but 0.02 when x < 0 and
// 2.0 when x > 2; then 0x255168(obj, 0x1DBC40 (a callback), &s) with s on the stack (0x20-byte frame, return address at
// +0x10). A null obj returns at once (v0 untouched).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, Inf is Inf); the EE
// FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1DBC78, Call255168WithClampedScale, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const float x = ctx->f[12];
    g.stf(f.at(0), x);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float low = asFloat(0x3CA3D70Au);
    ctx->f[0] = low;
    if (setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        g.stf(f.at(0), low);
    else
    {
        ctx->f[0] = 2.0f;
        if (setCC(ctx, FPU_C_LT_S(2.0f, x)))
            g.stf(f.at(0), 2.0f);
    }
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 5, 0x1DBC40u);
    call(rdram, ctx, runtime, 0x255168u);
    retVoid(ctx);
}
