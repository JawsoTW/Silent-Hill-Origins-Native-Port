// 0x2A9FA8 CallWithLocalVector (obj, m, a, v, t0): calls obj's class (+0x5C) +0x18 slot (obj, a, v', t0), where v' is v rotated by m's 3x3 part
// (a local vector) or v itself without m; when it gives a result and there is an m, 0x2A9A38(result, m); returns the result
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9FA8, CallWithLocalVector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 5), t0 = reg64(ctx, 8);
    const uint32_t obj = arg(ctx, 0), m = static_cast<uint32_t>(m64);
    Frame frame(ctx, 0x40);
    const uint32_t local = frame.at(0);
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    if (m64 != 0)
    {
        const uint32_t v = arg(ctx, 2);
        g.stf(local, add_s(add_s(mul_s(g.ldf(v), g.ldf(m)), mul_s(g.ldf(v + 4), g.ldf(m + 4))), mul_s(g.ldf(v + 8), g.ldf(m + 8))));
        g.stf(local + 4, add_s(add_s(mul_s(g.ldf(v), g.ldf(m + 0x10)), mul_s(g.ldf(v + 4), g.ldf(m + 0x14))), mul_s(g.ldf(v + 8), g.ldf(m + 0x18))));
        g.stf(local + 8, add_s(add_s(mul_s(g.ldf(v), g.ldf(m + 0x20)), mul_s(g.ldf(v + 4), g.ldf(m + 0x24))), mul_s(g.ldf(v + 8), g.ldf(m + 0x28))));
        setReg(ctx, 6, local);
    }
    setReg64(ctx, 7, t0);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0x18));
    const uint64_t r = reg64(ctx, 2);
    if (r != 0 && m64 != 0)
    {
        setReg64(ctx, 4, r);
        setReg64(ctx, 5, m64);
        jal(rdram, ctx, runtime, 0x2A9A38u);
    }
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
