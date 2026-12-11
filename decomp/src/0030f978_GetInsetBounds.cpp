// 0x30F978 GetInsetBounds (object, matrix, unused, box): copies the bounding box (min / max, two quadwords at +0x30 of the
// object's +0x40 data) to box, transforms it by matrix when there is one (0x2B3678(box, box, matrix)), then moves
// min up and max down by the object's margin (+0x4C) on all three axes; returns box
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x30F978, GetInsetBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), matrix = arg(ctx, 1);
    const uint64_t matrixReg = reg64(ctx, 5);
    const uint64_t boxReg = reg64(ctx, 7);
    const uint32_t box = arg(ctx, 3);
    const Frame frame(ctx, 0x30);
    const float margin = g.ldf(object + 0x4C);
    const uint32_t data = g.ld32(object + 0x40);
    g.stf(frame.at(8), margin);
    g.stf(frame.at(0), margin);
    g.stf(frame.at(4), margin);
    for (uint32_t i = 0; i < 0x20; i += 8) // two lq / sq
        g.st64((box & ~15u) + i, g.ld64(((data + 0x30) & ~15u) + i));
    setReg64(ctx, 6, matrixReg); // a2 = a1 (all 64 bits)
    if (matrixReg != 0)
        jal(rdram, ctx, runtime, 0x2B3678u, {box, box});
    const float m[3] = {g.ldf(frame.at(0)), g.ldf(frame.at(4)), g.ldf(frame.at(8))};
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(box + i * 4, add_s(g.ldf(box + i * 4), m[i]));
    float last = 0;
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(box + 0x10 + i * 4, last = sub_s(g.ldf(box + 0x10 + i * 4), m[i]));
    ctx->f[0] = last;
    setReg64(ctx, 2, boxReg);
    retVoid(ctx);
}
