// 0x2A6D60 BoxBounds (box, matrix, -, out): the world bounds of a box shape (half extents +0x40..+0x48, margin +0x4C): with a
// matrix, each axis' reach is the |rotation| column dotted with the extents, plus the margin, around the matrix origin
// (+0x30); out+0 = max corner, out+0x10 = min corner. Without one, +-(extent + margin). Returns out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A6D60, BoxBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t box = arg(ctx, 0), matrix = arg(ctx, 1), out = arg(ctx, 3);
    const float hz = g.ldf(box + 0x48), margin = g.ldf(box + 0x4C), hx = g.ldf(box + 0x40), hy = g.ldf(box + 0x44);
    const uint32_t sp = frame.at(0);
    g.stf(sp, margin); g.stf(sp + 4, margin); g.stf(sp + 8, margin);
    g.stf(sp + 0x10, hx); g.stf(sp + 0x14, hy); g.stf(sp + 0x18, hz);
    if (matrix != 0)
    {
        const auto reach = [&](int axis) {
            const float a = abs_s(g.ldf(matrix + axis * 4)), b = abs_s(g.ldf(matrix + 0x10 + axis * 4)), c = abs_s(g.ldf(matrix + 0x20 + axis * 4));
            return add_s(add_s(mul_s(hx, a), mul_s(hy, b)), mul_s(hz, c));
        };
        float ex = reach(0);
        g.stf(out, ex);
        float ey = reach(1);
        g.stf(out + 4, ey);
        float ez = reach(2);
        ex = add_s(ex, margin);
        ez = add_s(ez, margin);
        g.stf(out, ex);
        ey = add_s(ey, margin);
        g.stf(out + 8, ez);
        g.stf(out + 4, ey);
        g.stf(out + 0x10, sub_s(g.ldf(matrix + 0x30), ex));
        g.stf(out + 0x14, sub_s(g.ldf(matrix + 0x34), ey));
        g.stf(out + 0x18, sub_s(g.ldf(matrix + 0x38), ez));
        g.stf(out, add_s(g.ldf(matrix + 0x30), ex));
        const float maxY = add_s(g.ldf(matrix + 0x34), ey);
        g.stf(out + 4, maxY);
        g.stf(out + 8, add_s(g.ldf(matrix + 0x38), ez));
        ctx->f[0] = maxY;
    }
    else
    {
        const float z = add_s(hz, margin), x = add_s(hx, margin), y = add_s(hy, margin);
        g.stf(out + 8, z);
        g.stf(out, x);
        g.stf(out + 4, y);
        g.stf(out + 0x10, neg_s(x));
        g.stf(out + 0x14, neg_s(y));
        ctx->f[0] = neg_s(z);
        g.stf(out + 0x18, ctx->f[0]);
    }
    ret(ctx, out);
}
