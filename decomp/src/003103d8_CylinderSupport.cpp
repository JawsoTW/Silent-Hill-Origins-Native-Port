// 0x3103D8 CylinderSupport (cyl, flip, dir, out): the support feature of a cylinder (half height +0x40, radius +0x44) in direction
// dir: |dir.z| above [gp-0x7CBC]: out = (0, 0, +-1) and the 8 corner points of the end cap (into out->+0x50, two layouts picked by flip,
// which counts inverted when dir.z < 0; k = [gp-0x7CB8] * radius), out->+0x54 = 8, out->+0xC = +-height; else the rim point(s): the xy of
// dir made unit (0x2B4830) times the radius, at +-height for one point (|dir.z| above [gp-0x7CB4]) or both for two, into out->+0x10 (with
// out->+0x50 pointing there), out->+0x54 = 1 / 2, out = dir and out->+0xC = dot(first point, dir) (left in f0); returns out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x3103D8, CylinderSupport, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), cyl = arg(ctx, 0), dir = arg(ctx, 2), out = arg(ctx, 3), gp = reg(ctx, 28);
    bool flip = reg64(ctx, 5) != 0;
    const float zero = fbits(0);
    g.stf(sp + 0x60, ctx->f[20]);
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t w = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, w);
        g.st32(to + 8, z);
    };
    const auto finish = [&](float f0) {
        ctx->f[0] = f0;
        ctx->f[20] = g.ldf(sp + 0x60);
        ret(ctx, out);
    };
    // dot(p, out) in the game's order
    const auto dotOut = [&](uint32_t p) {
        return add_s(add_s(mul_s(g.ldf(p), g.ldf(out)), mul_s(g.ldf(p + 4), g.ldf(out + 4))), mul_s(g.ldf(p + 8), g.ldf(out + 8)));
    };

    // up = (0, 0, 1); the direction on the stack
    g.st32(sp + 0x10, 0);
    g.stf(sp + 0x18, fbits(0x3F800000u));
    g.st32(sp + 0x14, 0);
    copy12(sp, dir);
    ctx->f[20] = g.ldf(sp + 8); // dir.z, kept in f20 over the calls

    if (lt_s(g.ldf(gp - 0x7CBC), abs_s(ctx->f[20])))
    {
        // along the axis: the cap
        copy12(out, sp + 0x10);
        float h = g.ldf(cyl + 0x40);
        if (lt_s(ctx->f[20], zero))
        {
            g.stf(out, neg_s(g.ldf(out)));
            g.stf(out + 4, neg_s(g.ldf(out + 4)));
            g.stf(out + 8, neg_s(g.ldf(out + 8)));
            flip = !flip;
            h = neg_s(g.ldf(cyl + 0x40));
        }
        const float r = g.ldf(cyl + 0x44), k = mul_s(r, g.ldf(gp - 0x7CB8));
        const uint32_t p = g.ld32(out + 0x50);
        float f0;
        // eight (x, y, h) points round the rim: a / b are the layouts the game uses for the two windings
        static const int8_t a[8][2] = {{0, 1}, {2, 2}, {1, 0}, {2, -2}, {0, -1}, {-2, -2}, {-1, 0}, {-2, 2}};
        static const int8_t b[8][2] = {{0, 1}, {-2, 2}, {-1, 0}, {-2, -2}, {0, -1}, {2, -2}, {1, 0}, {2, 2}};
        const auto& layout = flip ? b : a;
        for (uint32_t i = 0; i < 8; i++)
        {
            // 1 = r, 2 = k (the 45-degree points), negated by the sign
            const auto pick = [&](int v) { return v == 0 ? zero : v == 1 ? r : v == -1 ? neg_s(r) : v == 2 ? k : neg_s(k); };
            g.stf(p + i * 0x10, pick(layout[i][0]));
            g.stf(p + i * 0x10 + 4, pick(layout[i][1]));
            g.stf(p + i * 0x10 + 8, h);
        }
        f0 = flip ? neg_s(k) : neg_s(r);
        g.stf(out + 0xC, h);
        g.st16(out + 0x54, 8);
        return finish(f0);
    }

    const bool one = lt_s(g.ldf(gp - 0x7CB4), abs_s(ctx->f[20]));
    // the rim direction: the xy of dir made unit, times the radius
    g.st32(sp + 8, 0);
    jal(rdram, ctx, runtime, 0x2B4830u, {sp, sp});
    const float r = g.ldf(cyl + 0x44);
    g.stf(sp, mul_s(g.ldf(sp), r));
    g.stf(sp + 4, mul_s(g.ldf(sp + 4), r));
    g.st32(out + 0x50, out + 0x10);
    if (one)
    {
        // one point, at the end the direction leans to
        const float h = g.ldf(cyl + 0x40);
        g.stf(sp + 8, h);
        if (lt_s(ctx->f[20], zero))
            g.stf(sp + 8, neg_s(h));
        copy12(out + 0x10, sp);
        g.st16(out + 0x54, 1);
        copy12(out, dir);
        const float d = dotOut(g.ld32(out + 0x50));
        g.stf(out + 0xC, d);
        return finish(d);
    }
    // two points, top and bottom
    g.stf(sp + 8, g.ldf(cyl + 0x40));
    copy12(out + 0x10, sp);
    const uint32_t points = g.ld32(out + 0x50);
    g.stf(sp + 8, neg_s(g.ldf(cyl + 0x40)));
    copy12(points + 0x10, sp);
    g.st16(out + 0x54, 2);
    copy12(out, dir);
    const float d = dotOut(sp);
    g.stf(out + 0xC, d);
    finish(d);
}
