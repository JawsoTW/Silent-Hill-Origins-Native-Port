// 0x2CCD68 AddPlanePoint2CCD68 (count, points, p, normal; f12 the plane's d): adds p, moved onto the plane n.x = d, to a 16-byte point list
// unless it is too close (within the plane) to the last point (squared distance below the float at gp-0x7DC0: returns 0)
// or, with two or more points, to the first one (gp-0x7DBC: returns 1, the polygon closed). Else the point goes at the
// end, *count grows and it returns 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2CCD68, AddPlanePoint2CCD68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0), points = arg(ctx, 1), p = arg(ctx, 2), n = arg(ctx, 3);
    float *const f = ctx->f;
    const float d = f[12];
    const Frame frame(ctx, 0x10);
    const uint32_t gap = frame.at(0);
    // the offset from q to p within the plane, stored on the stack as the game does; its squared length
    auto inPlane = [&](uint32_t q) {
        const float x = sub_s(g.ldf(p + 0), g.ldf(q + 0)), y = sub_s(g.ldf(p + 4), g.ldf(q + 4)), z = sub_s(g.ldf(p + 8), g.ldf(q + 8));
        const float nx = g.ldf(n + 0), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
        const float along = neg_s(add_s(add_s(mul_s(x, nx), mul_s(y, ny)), mul_s(z, nz)));
        const float px = add_s(x, mul_s(nx, along)), pz = add_s(z, mul_s(nz, along)), py = add_s(y, mul_s(ny, along));
        g.stf(gap + 0, px);
        g.stf(gap + 8, pz);
        g.stf(gap + 4, py);
        return add_s(add_s(mul_s(px, px), mul_s(py, py)), mul_s(pz, pz));
    };
    uint32_t c = g.ld32(count);
    if (c != 0)
    {
        f[0] = g.ldf(reg(ctx, 28) - 0x7DC0);
        if (lt_s(inPlane(points + (c << 4) - 0x10), f[0]))
        {
            ret(ctx, 0);
            return;
        }
        c = g.ld32(count);
        if (c >= 2)
        {
            f[0] = g.ldf(reg(ctx, 28) - 0x7DBC);
            if (lt_s(inPlane(points), f[0]))
            {
                ret(ctx, 1);
                return;
            }
        }
    }
    const float t = sub_s(d, add_s(add_s(mul_s(g.ldf(p + 0), g.ldf(n + 0)), mul_s(g.ldf(p + 4), g.ldf(n + 4))), mul_s(g.ldf(p + 8), g.ldf(n + 8))));
    const uint32_t at = points + (g.ld32(count) << 4);
    const uint32_t c2 = g.ld32(count);
    g.stf(at + 0, add_s(g.ldf(p + 0), mul_s(g.ldf(n + 0), t)));
    g.stf(at + 4, add_s(g.ldf(p + 4), mul_s(g.ldf(n + 4), t)));
    f[0] = mul_s(g.ldf(n + 8), t);
    g.stf(at + 8, add_s(g.ldf(p + 8), f[0]));
    g.st32(count, c2 + 1);
    ret(ctx, 0);
}
