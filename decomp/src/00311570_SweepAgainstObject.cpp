// 0x311570 SweepAgainstObject (obj, from, to, hit): tests the move from -> to against obj (radius +0x4C) with 0x2AA8E8(&res, from, &move, &normal;
// f12 = radius; normal starts as (0, 0, 1)); on a hit (> 0) hit = {obj, the point from + move * t (t = res.x / res.y), the
// normal, t at +0x1C} and returns 1; else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x311570, SweepAgainstObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    ctx->f[0] = fbits(0x3F800000u);
    g.stf(sp + 0x28, ctx->f[0]);
    g.st32(sp + 0x20, 0);
    g.st32(sp + 0x24, 0);
    const float dx = sub_s(g.ldf(to), g.ldf(from));
    const float dy = sub_s(g.ldf(to + 4), g.ldf(from + 4));
    const float dz = sub_s(g.ldf(to + 8), g.ldf(from + 8));
    g.stf(sp, dx);
    g.stf(sp + 4, dy);
    g.stf(sp + 8, dz);
    ctx->f[12] = g.ldf(obj + 0x4C);
    jal(rdram, ctx, runtime, 0x2AA8E8u, {sp + 0x10, from, sp, sp + 0x20});
    if (static_cast<int32_t>(reg(ctx, 2)) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    const float t = div_s(g.ldf(sp + 0x10), g.ldf(sp + 0x14));
    const float mx = g.ldf(sp), my = g.ldf(sp + 4), mz = g.ldf(sp + 8);
    g.st32(hit, obj);
    g.stf(hit + 0x1C, t);
    const float ox = mul_s(mx, t), oy = mul_s(my, t), oz = mul_s(mz, t);
    g.stf(hit + 4, add_s(g.ldf(from), ox));
    ctx->f[0] = add_s(g.ldf(from + 4), oy);
    g.stf(hit + 8, ctx->f[0]);
    g.stf(hit + 0xC, add_s(g.ldf(from + 8), oz));
    const uint64_t n01 = g.ldu64(sp + 0x20);
    const uint32_t n2 = g.ld32(sp + 0x28);
    g.stu64(hit + 0x10, n01);
    g.st32(hit + 0x18, n2);
    ret(ctx, 1);
}
