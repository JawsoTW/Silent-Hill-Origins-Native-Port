// 0x311EC8 ComputeInertiaTensor (obj, com, tensor, &mass): 0x311680(obj, &first, &second, &cross) gives the mass (f0, stored to *mass) and the summed
// moments; com = first / mass; tensor (3x3) = the inertia about com: diagonal (yy + zz, zz + xx, xx + yy) / mass minus the
// squared com terms, off-diagonal -cross / mass plus the com products; returns 1
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x311EC8, ComputeInertiaTensor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), com = arg(ctx, 1), t = arg(ctx, 2), massOut = arg(ctx, 3);
    jal(rdram, ctx, runtime, 0x311680u, {arg(ctx, 0), sp, sp + 0x10, sp + 0x20});
    const float mass = ctx->f[0];
    g.stf(massOut, mass);
    const float inv = div_s(fbits(0x3F800000u), mass);
    {
        const float x = mul_s(g.ldf(sp), inv), y = mul_s(g.ldf(sp + 4), inv), z = mul_s(g.ldf(sp + 8), inv);
        g.stf(com, x);
        g.stf(com + 4, y);
        g.stf(com + 8, z);
    }
    const float xx = g.ldf(sp + 0x10), yy = g.ldf(sp + 0x14), zz = g.ldf(sp + 0x18);
    const float ninv = neg_s(inv);
    const float xy = mul_s(ninv, g.ldf(sp + 0x20)), xz = mul_s(ninv, g.ldf(sp + 0x28));
    float dx = mul_s(inv, add_s(yy, zz)), dy = mul_s(inv, add_s(zz, xx));
    g.stf(t + 0xC, xy);
    const float yz = mul_s(ninv, g.ldf(sp + 0x24));
    g.stf(t + 4, xy);
    float dz = mul_s(inv, add_s(xx, yy));
    g.stf(t, dx);
    g.stf(t + 0x10, dy);
    g.stf(t + 0x1C, yz);
    g.stf(t + 0x20, dz);
    g.stf(t + 0x14, yz);
    g.stf(t + 8, xz);
    g.stf(t + 0x18, xz);
    auto sq = [&](uint32_t a, uint32_t b) { const float u = g.ldf(a), w = g.ldf(b); return add_s(mul_s(u, u), mul_s(w, w)); };
    dx = sub_s(dx, sq(com + 4, com + 8));
    g.stf(t, dx);
    dy = sub_s(dy, sq(com + 8, com));
    g.stf(t + 0x10, dy);
    dz = sub_s(dz, sq(com, com + 4));
    g.stf(t + 0x20, dz);
    auto prod = [&](uint32_t a, uint32_t b) { const float u = g.ldf(a), w = g.ldf(b); return mul_s(w, u); };
    const float pxy = add_s(xy, prod(com + 4, com));
    g.stf(t + 4, pxy);
    g.stf(t + 0xC, pxy);
    const float pyz = add_s(yz, prod(com + 8, com + 4));
    g.stf(t + 0x14, pyz);
    g.stf(t + 0x1C, pyz);
    ctx->f[0] = prod(com, com + 8);
    const float pxz = add_s(xz, ctx->f[0]);
    g.stf(t + 8, pxz);
    g.stf(t + 0x18, pxz);
    ret(ctx, 1);
}
