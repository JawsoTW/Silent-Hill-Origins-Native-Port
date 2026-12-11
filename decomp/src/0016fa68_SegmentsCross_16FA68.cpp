// 0x16FA68 SegmentsCross_16FA68(first, second): whether two 2D segments (each two x, y points, 16 bytes) touch or
// cross: the ends of each lie on different sides of (or on) the other, by the turn test below. Returns 1 or 0; f0 and
// lo / hi are left as the last turn test and product leave them.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

namespace
{
    struct Point
    {
        float x, y;
    };

    // which way a -> b -> c turns: 1 / -1 by the cross product, and for points in a line -1 when c is behind a,
    // 1 when c is past b and 0 when c is on the segment. f0 is what the game leaves in it.
    int32_t turn(R5900Context *ctx, Point a, Point b, Point c)
    {
        using namespace ps2x_decomp_fpu;
        const float dx1 = sub_s(b.x, a.x), dy1 = sub_s(b.y, a.y);
        const float dy2 = sub_s(c.y, a.y), dx2 = sub_s(c.x, a.x);
        const float lhs = mul_s(dx1, dy2), rhs = mul_s(dy1, dx2);
        ctx->f[0] = lhs;
        if (lt_s(lhs, rhs))
            return 1;
        if (lt_s(rhs, lhs))
            return -1;
        ctx->f[0] = mul_s(dx1, dx2);
        if (lt_s(ctx->f[0], 0.0f))
            return -1;
        ctx->f[0] = mul_s(dy1, dy2);
        if (lt_s(ctx->f[0], 0.0f))
            return -1;
        const float along = add_s(mul_s(dx1, dx1), mul_s(dy1, dy1));
        ctx->f[0] = add_s(mul_s(dx2, dx2), mul_s(dy2, dy2));
        return le_s(ctx->f[0], along) ? 0 : 1;
    }
}

PS2X_DECOMP(0x16FA68, SegmentsCross_16FA68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), second = arg(ctx, 1);
    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s / c.lt.s / c.le.s go through the recompiler's FPU helpers.
    const auto point = [&](uint32_t at) { return Point{g.ldf(at), g.ldf(at + 4)}; };
    const Point a = point(first), b = point(first + 8), c = point(second), d = point(second + 8);
    const auto mult = [ctx](int32_t x, int32_t y) {
        const int64_t product = int64_t(x) * y;
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return int32_t(product);
    };

    const int32_t c1 = turn(ctx, a, b, c);
    if (mult(c1, turn(ctx, a, b, d)) > 0)
        return ret(ctx, 0);
    const int32_t c3 = turn(ctx, c, d, a);
    ret(ctx, mult(c3, turn(ctx, c, d, b)) < 1 ? 1 : 0);
}
