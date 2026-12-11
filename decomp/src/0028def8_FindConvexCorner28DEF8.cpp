// 0x28DEF8 FindConvexCorner28DEF8(polygon): walks the polygon's ring of corners (start +4, next +0, point index +4
// into the 2D points at +0x10) from the start, and for each edge a->b takes the unit normal (b.y - a.y, a.x - b.x;
// 0x24EAF0) and the next corner c: the first with (a - c) . normal > 0 becomes the polygon's start (a) and is
// handed back as b. NULL when no corner qualifies before the walk comes round again.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x28DEF8, FindConvexCorner28DEF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    const float savedF20 = ctx->f[20];
    // the game's own frame holds what its prologue saved (the normalize gets a pointer into it)
    const int kSaved[][2] = {{19, 0x50}, {20, 0x40}, {21, 0x30}, {17, 0x70}, {18, 0x60}, {16, 0x80}};
    for (const auto& save : kSaved)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(save[1]))), &ctx->r[save[0]], 16);
    g.stf(frame.at(0x90), savedF20);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t polygon = arg(ctx, 0);
    const uint32_t normal = frame.at(0x10), diff = frame.at(0);
    ctx->f[20] = 0.0f;
    uint32_t a = g.ld32(polygon + 4u), b = g.ld32(a), c = g.ld32(b), found = 0;
    for (;;)
    {
        uint32_t points = g.ld32(polygon + 0x10u);
        uint32_t pa = (g.ld32(a + 4u) << 3) + points, pb = (g.ld32(b + 4u) << 3) + points;
        const float ny = sub_s(g.ldf(pb + 4u), g.ldf(pa + 4u));
        g.stf(normal, ny);
        const float nx = sub_s(g.ldf(pa), g.ldf(pb));
        g.stf(normal + 4u, nx);
        ctx->f[0] = g.ldf(pb);
        ctx->f[1] = nx;
        setReg(ctx, 6, points);
        call(rdram, ctx, runtime, 0x24EAF0u, {normal, normal});
        points = g.ld32(polygon + 0x10u);
        pa = (g.ld32(a + 4u) << 3) + points;
        const uint32_t pc = (g.ld32(c + 4u) << 3) + points;
        const float n0 = g.ldf(normal), n1 = g.ldf(normal + 4u);
        const float dx = sub_s(g.ldf(pa), g.ldf(pc));
        g.stf(diff, dx);
        const float cy = g.ldf(pc + 4u);
        const float dy = sub_s(g.ldf(pa + 4u), cy);
        const float dot = add_s(mul_s(dx, n0), mul_s(dy, n1));
        g.stf(diff + 4u, dy);
        ctx->f[0] = cy;
        ctx->f[1] = dy;
        ctx->f[2] = dot;
        ctx->f[3] = mul_s(dy, n1);
        ctx->f[4] = n0;
        if (lt_s(0.0f, dot))
        {
            g.st32(polygon + 4u, a);
            found = b;
            break;
        }
        a = b;
        b = c;
        c = g.ld32(c);
        if (a == g.ld32(polygon + 4u))
            break;
    }
    ctx->f[20] = savedF20;
    return ret(ctx, found);
}
