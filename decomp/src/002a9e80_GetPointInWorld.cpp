// 0x2A9E80 GetPointInWorld (obj, m, which): p = obj's class (+0x5C) +8 slot (obj, which) (0 gives 0); with a matrix m, p is moved into its space
// in place: p = (p.x * row0 + p.y * row1 + p.z * row2) + m->+0x30..; returns p
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9E80, GetPointInWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t m64 = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), m = static_cast<uint32_t>(m64);
    Frame frame(ctx, 0x30);
    const uint32_t tmp = frame.at(0);
    setReg64(ctx, 5, reg64(ctx, 6));
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 8));
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 == 0 || m64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t p = static_cast<uint32_t>(p64);
    const float x = add_s(add_s(mul_s(g.ldf(p), g.ldf(m)), mul_s(g.ldf(p + 4), g.ldf(m + 0x10))), mul_s(g.ldf(p + 8), g.ldf(m + 0x20)));
    g.stf(tmp, x);
    const float y = add_s(add_s(mul_s(g.ldf(p), g.ldf(m + 4)), mul_s(g.ldf(p + 4), g.ldf(m + 0x14))), mul_s(g.ldf(p + 8), g.ldf(m + 0x24)));
    g.stf(tmp + 4, y);
    const float z = add_s(add_s(mul_s(g.ldf(p), g.ldf(m + 8)), mul_s(g.ldf(p + 4), g.ldf(m + 0x18))), mul_s(g.ldf(p + 8), g.ldf(m + 0x28)));
    g.stf(tmp + 8, z);
    g.stf(p, add_s(x, g.ldf(m + 0x30)));
    const float m34 = g.ldf(m + 0x34);
    g.stf(p + 4, add_s(g.ldf(tmp + 4), m34));
    const float m38 = g.ldf(m + 0x38);
    ctx->f[0] = add_s(g.ldf(tmp + 8), m38);
    g.stf(p + 8, ctx->f[0]);
    retVoid(ctx);
}
