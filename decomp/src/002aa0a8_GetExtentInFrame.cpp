// 0x2AA0A8 GetExtentInFrame (obj, frame, dir, &a, &b): with a frame (3 rows + position at +0x30), dir is turned into the frame's space
// and the shape's own +0x20 class call (obj->+0x5C) gives the extent along it, then both results are moved by
// dot(dir, position); without one the call gets dir as it is; returns f0 = b
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA0A8, GetExtentInFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t obj64 = reg64(ctx, 4), out1 = reg64(ctx, 7), out2 = reg64(ctx, 8);
    const uint32_t obj = static_cast<uint32_t>(obj64), m = arg(ctx, 1), dir = arg(ctx, 2);
    float offset = 0.0f;
    uint32_t local = dir;
    if (m != 0)
    {
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        offset = add_s(add_s(mul_s(x, g.ldf(m + 0x30)), mul_s(y, g.ldf(m + 0x34))), mul_s(z, g.ldf(m + 0x38)));
        local = frame.at(0);
        g.stf(local, add_s(add_s(mul_s(x, g.ldf(m)), mul_s(y, g.ldf(m + 4))), mul_s(z, g.ldf(m + 8))));
        g.stf(local + 4, add_s(add_s(mul_s(g.ldf(dir), g.ldf(m + 0x10)), mul_s(g.ldf(dir + 4), g.ldf(m + 0x14))),
                               mul_s(g.ldf(dir + 8), g.ldf(m + 0x18))));
        g.stf(local + 8, add_s(add_s(mul_s(g.ldf(dir), g.ldf(m + 0x20)), mul_s(g.ldf(dir + 4), g.ldf(m + 0x24))),
                               mul_s(g.ldf(dir + 8), g.ldf(m + 0x28))));
        setReg(ctx, 6, local);
    }
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, local);
    setReg64(ctx, 6, out1);
    setReg64(ctx, 7, out2);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0x20));
    const uint32_t a = static_cast<uint32_t>(out1), b = static_cast<uint32_t>(out2);
    g.stf(a, add_s(g.ldf(a), offset));
    ctx->f[0] = add_s(g.ldf(b), offset);
    g.stf(b, ctx->f[0]);
    retVoid(ctx);
}
