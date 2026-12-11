// 0x125D90 GetViewAxes(obj, fwd, right): without obj->+0xBD0: right = (1, 0, 0) and fwd = (0, 0, 1)
// (returns 0, f0 = 0.0); else v = ((0x1D8030())->+0xC)->+4 and, when there is one, right = v->+0x10 and fwd =
// v->+0x30 (12 bytes each), fwd = v->+0x20 instead when that one's y is below -0.7 or above 0.7; returns v (f0 = the
// last limit compared)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x125D90, GetViewAxes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), fwd = arg(ctx, 1), right = arg(ctx, 2);
    const uint32_t on = g.ld32(obj + 0xBD0);
    if (on == 0)
    {
        const float zero = 0.0f, one = 1.0f;
        g.stf(right + 4, zero);
        g.stf(right + 0, one);
        g.stf(right + 8, zero);
        g.stf(fwd + 0, zero);
        g.stf(fwd + 8, one);
        g.stf(fwd + 4, zero);
        ctx->f[0] = zero;
        ret(ctx, on);
        return;
    }
    const uint32_t p = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t v = g.ld32(g.ld32(p + 0xC) + 4);
    if (v == 0)
    {
        ret(ctx, v);
        return;
    }
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    copy12(right, v + 0x10);
    copy12(fwd, v + 0x30);
    const float y = g.ldf(fwd + 4);
    const float lo = asFloat(0xBF333333u), hi = asFloat(0x3F333333u);
    ctx->f[0] = lo;
    bool steep = setCC(ctx, FPU_C_LT_S(y, lo));
    if (!steep)
    {
        ctx->f[0] = hi;
        steep = setCC(ctx, FPU_C_LT_S(hi, y));
    }
    if (steep)
        copy12(fwd, v + 0x20);
    ret(ctx, v);
}
