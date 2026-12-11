// 0x150790 ShapesOverlap(a, b): whether sphere b (centre +0, radius +0xC) touches shape a by its kind
// a->+0x40: 2 = an upright band (height +0x1C around a.y; b's centre must be within it and within a.r + b.r of a,
// and then it counts only when b reaches out past the radius a->+0x18); 3 = a slab whose normal is a->+0x34 (the
// distance is measured across the axis normal x the up vector at 0x692308, both normalised with Vec3Normalize
// (0x24EA20)); others = two spheres; returns 1 / 0 (f0 = the last value the game worked out)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x150790, ShapesOverlap, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t kind = g.ld32(a + 0x40);
    if (kind == 2)
    {
        const float ay = g.ldf(a + 4), h = g.ldf(a + 0x1C), by = g.ldf(b + 4);
        ctx->f[0] = FPU_ADD_S(ay, h);
        if (setCC(ctx, FPU_C_LT_S(ctx->f[0], by)))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = FPU_SUB_S(ay, h);
        if (setCC(ctx, FPU_C_LT_S(by, ctx->f[0])))
        {
            ret(ctx, 0);
            return;
        }
        const float dy = FPU_SUB_S(by, ay);
        const float dx = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
        const float dz = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
        g.stf(frame.at(4), dy);
        g.stf(frame.at(0), dx);
        g.stf(frame.at(8), dz);
        const float br = g.ldf(b + 0xC), ar = g.ldf(a + 0xC);
        const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        ctx->f[0] = FPU_ADD_S(FPU_MUL_S(br, br), FPU_MUL_S(ar, ar));
        if (setCC(ctx, FPU_C_LT_S(ctx->f[0], d2)))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = FPU_ADD_S(FPU_SQRT_S(d2), br);
        ret(ctx, setCC(ctx, FPU_C_LT_S(ctx->f[0], g.ldf(a + 0x18))) ? 0u : 1u);
        return;
    }
    if (kind == 3)
    {
        const uint32_t n = frame.at(0), up = frame.at(0x10), side = frame.at(0x20);
        g.stu64(n, g.ldu64(a + 0x34));
        g.st32(n + 8, g.ld32(a + 0x3C));
        call(rdram, ctx, runtime, 0x24EA20u, {n, n});
        g.stu64(up, g.ldu64(0x692308u));
        g.st32(up + 8, g.ld32(0x692310u));
        const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float nx = g.ldf(n + 0), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
        g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, nz), FPU_MUL_S(uz, ny)));
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, ny), FPU_MUL_S(uy, nx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, nx), FPU_MUL_S(ux, nz)));
        call(rdram, ctx, runtime, 0x24EA20u, {side, side});
        const float bx = g.ldf(b + 0), ax = g.ldf(a + 0), by = g.ldf(b + 4), ay = g.ldf(a + 4);
        const float bz = g.ldf(b + 8), az = g.ldf(a + 8);
        const float sx = g.ldf(side + 0), sy = g.ldf(side + 4), sz = g.ldf(side + 8);
        const float proj = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(sx, FPU_SUB_S(bx, ax)), FPU_MUL_S(sy, FPU_SUB_S(by, ay))),
                                     FPU_MUL_S(sz, FPU_SUB_S(bz, az)));
        const float px = FPU_MUL_S(sx, proj), pz = FPU_MUL_S(sz, proj), py = FPU_MUL_S(sy, proj);
        g.stf(side + 0, px);
        g.stf(side + 8, pz);
        g.stf(side + 4, py);
        const float qx = FPU_ADD_S(ax, px), qy = FPU_ADD_S(ay, py), qz = FPU_ADD_S(az, pz);
        g.stf(frame.at(0x40), qx);
        g.stf(frame.at(0x44), qy);
        g.stf(frame.at(0x48), qz);
        const float ex = FPU_SUB_S(qx, bx), ey = FPU_SUB_S(qy, by), ez = FPU_SUB_S(qz, bz);
        g.stf(frame.at(0x30), ex);
        g.stf(frame.at(0x34), ey);
        g.stf(frame.at(0x38), ez);
        const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ex, ex), FPU_MUL_S(ey, ey)), FPU_MUL_S(ez, ez));
        const float r = FPU_ADD_S(g.ldf(a + 0xC), g.ldf(b + 0xC));
        ctx->f[0] = FPU_MUL_S(r, r);
        ret(ctx, setCC(ctx, FPU_C_LT_S(ctx->f[0], d2)) ? 0u : 1u);
        return;
    }
    const float dx = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
    const float dy = FPU_SUB_S(g.ldf(b + 4), g.ldf(a + 4));
    const float dz = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
    g.stf(frame.at(0), dx);
    g.stf(frame.at(4), dy);
    g.stf(frame.at(8), dz);
    const float br = g.ldf(b + 0xC), ar = g.ldf(a + 0xC);
    const float rr = FPU_ADD_S(FPU_MUL_S(br, br), FPU_MUL_S(ar, ar));
    ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ret(ctx, setCC(ctx, FPU_C_LT_S(rr, ctx->f[0])) ? 0u : 1u);
}
