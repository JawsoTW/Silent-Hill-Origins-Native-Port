// 0x252530 SegmentLength(seg): the distance between the two points of seg (+0 and +0xC): 0x24EAA0 Vec3Length of their
// difference, made on the stack as the original does; v0 = seg, f0 = the length.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x252530, SegmentLength, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t seg = arg(ctx, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = seg (the callee leaves it)
    const float z1 = g.ldf(seg + 0x14), x0 = g.ldf(seg), x1 = g.ldf(seg + 0xC), y0 = g.ldf(seg + 4),
                y1 = g.ldf(seg + 0x10), z0 = g.ldf(seg + 8);
    const Frame f(ctx, 0x20);
    g.stf(f.at(0), sub_s(x0, x1));
    g.stf(f.at(4), sub_s(y0, y1));
    g.stf(f.at(8), sub_s(z0, z1));
    call(rdram, ctx, runtime, 0x24EAA0u, {f.at(0)});
    ctx->pc = reg(ctx, 31);
}
