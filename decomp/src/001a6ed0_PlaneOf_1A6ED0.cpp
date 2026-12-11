// 0x1A6ED0 PlaneOf_1A6ED0(plane, tri): the normal of the triangle at tri+4/+0x10/+0x1C, (p1 - p0) x (p2 - p0),
// scaled to length 1 when its length (sqrt of 0x1190B0(plane, plane)) is above 0, and +0x10 = -(normal . p0).
// Returns plane.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A6ED0, PlaneOf_1A6ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plane = arg(ctx, 0), tri = arg(ctx, 1);
    const uint32_t p0 = tri + 4u, p1 = tri + 0x10u, p2 = tri + 0x1Cu;
    Frame f(ctx, 0x50);
    g.st64(f.at(0x20u), reg64(ctx, 31)); // the prologue's saves, which 0x1190B0 sees next to the edges
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[17], 16);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
    }
    const float e1x = FPU_SUB_S(g.ldf(p1), g.ldf(p0));
    g.stf(f.at(0), e1x);
    const float e1y = FPU_SUB_S(g.ldf(p1 + 4u), g.ldf(p0 + 4u));
    g.stf(f.at(4u), e1y);
    const float e1z = FPU_SUB_S(g.ldf(p1 + 8u), g.ldf(p0 + 8u));
    g.stf(f.at(8u), e1z);
    const float e2x = FPU_SUB_S(g.ldf(p2), g.ldf(p0));
    g.stf(f.at(0x10u), e2x);
    const float e2y = FPU_SUB_S(g.ldf(p2 + 4u), g.ldf(p0 + 4u));
    g.stf(f.at(0x14u), e2y);
    const float e2z = FPU_SUB_S(g.ldf(p2 + 8u), g.ldf(p0 + 8u));
    g.stf(f.at(0x18u), e2z);
    g.stf(plane + 8u, FPU_SUB_S(FPU_MUL_S(e1x, e2y), FPU_MUL_S(e1y, e2x)));
    g.stf(plane + 4u, FPU_SUB_S(FPU_MUL_S(e1z, e2x), FPU_MUL_S(e1x, e2z)));
    g.stf(plane, FPU_SUB_S(FPU_MUL_S(e1y, e2z), FPU_MUL_S(e1z, e2y)));
    setReg(ctx, 2, p1);
    setReg(ctx, 3, p2);
    call(rdram, ctx, runtime, 0x1190B0u, {plane, plane});
    const float len = FPU_SQRT_S(ctx->f[0]);
    const float scale = FPU_C_OLT_S(0.0f, len) ? FPU_DIV_S(1.0f, len) : len;
    const float nx = FPU_MUL_S(g.ldf(plane), scale), ny = FPU_MUL_S(g.ldf(plane + 4u), scale), nz = FPU_MUL_S(g.ldf(plane + 8u), scale);
    g.stf(plane, nx);
    g.stf(plane + 4u, ny);
    g.stf(plane + 8u, nz);
    ctx->f[0] = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, g.ldf(p0)), FPU_MUL_S(ny, g.ldf(p0 + 4u))), FPU_MUL_S(nz, g.ldf(p0 + 8u))));
    g.stf(plane + 0x10u, ctx->f[0]);
    ret(ctx, plane);
}
