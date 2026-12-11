// 0x2CFDA0 PairSupportPoint (out, dir, flip, pair, t0 = offset or 0): the support point of the difference of the two shapes of `pair` along
// dir (the support mapping used by a GJK-style distance test). pair +0 / +4 are the shapes; each shape's +8 is its
// geometry (+0x5C points at its u16 type) and +0x10 its transform. When both are type 7 it hands over to 0x2CECF8.
// Otherwise it asks 0x2A9890 for shape 0's furthest point along dir and shape 1's along -dir (the other way round when
// flip > 0), stores shape 1's point at out +0xC and the difference at out +0 (plus the offset when there is one),
// and returns out . dir in f0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2CFDA0, PairSupportPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), dir = arg(ctx, 1), pair = arg(ctx, 3), offset = arg(ctx, 4);
    const int32_t flip = static_cast<int32_t>(arg(ctx, 2));
    float *const f = ctx->f;
    const Frame frame(ctx, 0x70);
    auto type = [&](uint32_t shape) { return g.ld16(g.ld32(g.ld32(shape + 8) + 0x5C)); };
    if (type(g.ld32(pair)) == 7 && type(g.ld32(pair + 4)) == 7)
    {
        jal(rdram, ctx, runtime, 0x2CECF8u, {out, dir}); // a2, a3 and t0 go on as they came in
        retVoid(ctx);
        return;
    }
    const uint32_t back = frame.at(0), first = frame.at(0x10); // -dir, shape 0's point
    f[0] = g.ldf(dir + 0);
    f[1] = g.ldf(dir + 4);
    f[2] = g.ldf(dir + 8);
    f[0] = neg_s(f[0]);
    f[1] = neg_s(f[1]);
    f[2] = neg_s(f[2]);
    g.stf(back + 0, f[0]);
    g.stf(back + 4, f[1]);
    g.stf(back + 8, f[2]);
    // PS2RECOMP-QUIRK: blez tests only the low 32 bits of the incoming a2 in PS2Recomp (all 64 on the PS2)
    const uint32_t dir0 = flip > 0 ? dir : back, dir1 = flip > 0 ? back : dir;
    uint32_t shape = g.ld32(pair);
    jal(rdram, ctx, runtime, 0x2A9890u, {g.ld32(shape + 8), g.ld32(shape + 0x10), dir0, first});
    shape = g.ld32(pair + 4);
    jal(rdram, ctx, runtime, 0x2A9890u, {g.ld32(shape + 8), g.ld32(shape + 0x10), dir1, out + 0xC});
    f[2] = g.ldf(first + 0);
    f[0] = g.ldf(out + 0xC);
    f[3] = g.ldf(first + 4);
    f[4] = sub_s(f[2], f[0]);
    f[1] = g.ldf(out + 0x10);
    f[2] = g.ldf(first + 8);
    f[0] = g.ldf(out + 0x14);
    f[3] = sub_s(f[3], f[1]);
    g.stf(out + 0, f[4]);
    f[2] = sub_s(f[2], f[0]);
    g.stf(out + 4, f[3]);
    g.stf(out + 8, f[2]);
    if (offset != 0)
    {
        f[0] = g.ldf(offset + 0);
        f[0] = add_s(f[4], f[0]);
        g.stf(out + 0, f[0]);
        f[1] = g.ldf(offset + 4);
        f[1] = add_s(f[3], f[1]);
        g.stf(out + 4, f[1]);
        f[0] = g.ldf(offset + 8);
        f[0] = add_s(f[2], f[0]);
        g.stf(out + 8, f[0]);
    }
    f[0] = g.ldf(dir + 0);
    f[2] = g.ldf(out + 0);
    f[3] = g.ldf(out + 4);
    f[4] = g.ldf(dir + 4);
    f[2] = mul_s(f[2], f[0]);
    f[0] = g.ldf(out + 8);
    f[3] = mul_s(f[3], f[4]);
    f[1] = g.ldf(dir + 8);
    f[0] = mul_s(f[0], f[1]);
    f[2] = add_s(f[2], f[3]);
    f[0] = add_s(f[2], f[0]);
    retVoid(ctx);
}
