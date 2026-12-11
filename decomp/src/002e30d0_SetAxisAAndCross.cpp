// 0x2E30D0 SetAxisAAndCross (obj, unused, v): copies the 12-byte v to obj + 0x58, then obj + 0x70 = the cross product of the axes at
// +0x58 and +0x64 and sets bit 3 of obj->+0x88; returns obj, f0 = the cross product's z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E30D0, SetAxisAAndCross, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x58, xy);
    g.st32(obj + 0x60, z);
    const float ax = g.ldf(obj + 0x58), ay = g.ldf(obj + 0x5C), az = g.ldf(obj + 0x60);
    const float bx = g.ldf(obj + 0x64), by = g.ldf(obj + 0x68), bz = g.ldf(obj + 0x6C);
    const float cx = sub_s(mul_s(ay, bz), mul_s(az, by));
    const float cz = sub_s(mul_s(ax, by), mul_s(ay, bx));
    const float cy = sub_s(mul_s(az, bx), mul_s(ax, bz));
    g.stf(obj + 0x70, cx);
    g.stf(obj + 0x78, cz);
    g.stf(obj + 0x74, cy);
    ctx->f[0] = cz;
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 8u);
    ret(ctx, obj);
}
