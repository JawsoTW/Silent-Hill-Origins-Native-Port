// 0x1A7B70 PullInsideTriangle_1A7B70(tri, pos): from the triangle's centre (the mean of its corners +4, +0x10, +0x1C)
// to pos (x at +0, z at +4) it asks 0x1A7358(tri, &segment, &t, &u, &hit) where the segment leaves the triangle.
// Result 0 moves pos to the centre; result 2 moves it from the centre toward the hit point by the hit distance less
// 1 (or 0.9 of it when it is 10 or less). Returns 1 then, 0 for any other result (pos unchanged).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A7B70, PullInsideTriangle_1A7B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x90);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x70u), q[0]);
        g.st64(f.at(0x78u), q[1]);
        g.st64(f.at(0x60u), reg64(ctx, 31));
        g.stf(f.at(0x80u), ctx->f[20]);
    }
    auto corner = [&](uint32_t off, uint32_t k) { return g.ldf(tri + off + k * 4u); };
    float sum[3], centre[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        sum[k] = FPU_ADD_S(corner(4u, k), corner(0x10u, k));
        g.stf(f.at(0x40u + k * 4u), sum[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(f.at(0x30u + k * 4u), sum[k]);
    for (uint32_t k = 0; k < 3; ++k)
    {
        sum[k] = FPU_ADD_S(sum[k], corner(0x1Cu, k));
        g.stf(f.at(0x40u + k * 4u), sum[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(f.at(0x20u + k * 4u), sum[k]);
    const float third = asFloat(0x3EAAAA3Bu);
    for (uint32_t k = 0; k < 3; ++k)
    {
        centre[k] = FPU_MUL_S(sum[k], third);
        g.stf(f.at(0x40u + k * 4u), centre[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(f.at(0x10u + k * 4u), centre[k]);
    const float cx = centre[0], cz = centre[2];
    g.stf(f.at(0x40u), cx);
    g.stf(f.at(0x44u), cz);
    g.stf(f.at(0x20u), cx); // segment: centre (x, z) to pos
    g.stf(f.at(0x24u), cz);
    g.st64(f.at(0x28u), g.ld64(pos));
    g.st32(f.at(0x38u), 0);
    const int32_t result = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1A7358u, {tri, f.at(0x20u), f.at(0x50u), f.at(0x54u), f.at(0)}));
    if (result == 0)
    {
        g.stf(pos, cx);
        g.stf(pos + 4u, cz);
        ctx->f[0] = cz;
        ret(ctx, 1);
        return;
    }
    if (result != 2)
    {
        ret(ctx, 0);
        return;
    }
    auto checkedSqrt = [&](float v) // the recompiled sqrt.s, with the library call for a NaN result kept
    {
        float r = FPU_SQRT_S(v);
        if (!FPU_C_EQ_S(r, r))
        {
            ctx->f[12] = v;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            r = ctx->f[0];
        }
        return r;
    };
    float dx = FPU_SUB_S(g.ldf(f.at(0)), cx);
    float dz = FPU_SUB_S(g.ldf(f.at(4u)), cz);
    g.stf(f.at(0x40u), dx);
    const float dist = checkedSqrt(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dz, dz)));
    g.stf(f.at(0x44u), dz);
    const float len2 = FPU_ADD_S(FPU_MUL_S(g.ldf(f.at(0x40u)), g.ldf(f.at(0x40u))), FPU_MUL_S(g.ldf(f.at(0x44u)), g.ldf(f.at(0x44u))));
    if (FPU_C_EQ_S(len2, 0.0f))
    {
        g.stf(f.at(0x44u), 0.0f);
        g.stf(f.at(0x40u), 0.0f);
    }
    else
    {
        const float inv = FPU_DIV_S(1.0f, checkedSqrt(len2));
        g.stf(f.at(0x40u), FPU_MUL_S(g.ldf(f.at(0x40u)), inv));
        g.stf(f.at(0x44u), FPU_MUL_S(g.ldf(f.at(0x44u)), inv));
    }
    const float step = FPU_C_LT_S(10.0f, dist) ? FPU_SUB_S(dist, 1.0f) : FPU_MUL_S(dist, asFloat(0x3F666666u));
    g.stf(f.at(0x40u), FPU_MUL_S(g.ldf(f.at(0x40u)), step));
    g.stf(f.at(0x44u), FPU_MUL_S(g.ldf(f.at(0x44u)), step));
    const float nx = FPU_ADD_S(g.ldf(f.at(0x10u)), g.ldf(f.at(0x40u)));
    const float nz = FPU_ADD_S(g.ldf(f.at(0x18u)), g.ldf(f.at(0x44u)));
    g.stf(pos, nx);
    g.stf(pos + 4u, nz);
    ctx->f[0] = nz;
    ret(ctx, 1);
}
