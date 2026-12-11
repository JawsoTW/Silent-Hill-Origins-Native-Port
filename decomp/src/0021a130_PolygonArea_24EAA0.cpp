// 0x21A130 PolygonArea_24EAA0(poly): area of the polygon {+4 first vertex, +8 count; vertices {x, y, z} linked by
// +0x10}: 0 when there is no vertex or fewer than 3; else the sum over the fan triangles of 0.5 * 0x24EAA0(&cross)
// (vector length), cross = (b - a) x (c - a) kept on the stack. Returned in f0.
// (0x90-byte frame: edges at +0 / +0x10, cross at +0x20, return address +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x21A130, PolygonArea_24EAA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0);
    Frame f(ctx, 0x90);
    auto save128 = [&](uint32_t at, int r) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(at, q[0]);
        g.st64(at + 8u, q[1]);
    };
    save128(f.at(0x60), 17);
    save128(f.at(0x40), 19);
    save128(f.at(0x50), 18);
    g.st64(f.at(0x30), reg64(ctx, 31));
    save128(f.at(0x70), 16);
    const uint32_t a = g.ld32(poly + 4u);
    ctx->f[0] = 0.0f;
    if (a == 0)
        return retVoid(ctx);
    if (static_cast<int32_t>(g.ld32(poly + 8u)) < 3)
        return ret(ctx, g.ld32(poly + 8u) - 2u); // count - 2, from the branch's delay slot
    uint32_t b = g.ld32(a + 0x10u);
    float area = 0.0f;
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(poly + 8u)) - 2;)
    {
        const float e1x = FPU_SUB_S(g.ldf(b), g.ldf(a));
        g.stf(f.at(0), e1x);
        const float e1y = FPU_SUB_S(g.ldf(b + 4u), g.ldf(a + 4u));
        g.stf(f.at(4), e1y);
        const float e1z = FPU_SUB_S(g.ldf(b + 8u), g.ldf(a + 8u));
        g.stf(f.at(8), e1z);
        const float e2x = FPU_SUB_S(g.ldf(g.ld32(b + 0x10u)), g.ldf(a));
        g.stf(f.at(0x10), e2x);
        const float e2y = FPU_SUB_S(g.ldf(g.ld32(b + 0x10u) + 4u), g.ldf(a + 4u));
        g.stf(f.at(0x14), e2y);
        const float e2z = FPU_SUB_S(g.ldf(g.ld32(b + 0x10u) + 8u), g.ldf(a + 8u));
        g.stf(f.at(0x18), e2z);
        const float cz = FPU_SUB_S(FPU_MUL_S(e1x, e2y), FPU_MUL_S(e1y, e2x));
        const float cy = FPU_SUB_S(FPU_MUL_S(e1z, e2x), FPU_MUL_S(e1x, e2z));
        const float cx = FPU_SUB_S(FPU_MUL_S(e1y, e2z), FPU_MUL_S(e1z, e2y));
        g.stf(f.at(0x28), cz);
        g.stf(f.at(0x24), cy);
        g.stf(f.at(0x20), cx);
        setReg(ctx, 4, f.at(0x20));
        call(rdram, ctx, runtime, 0x24EAA0u);
        ++k;
        area = FPU_ADD_S(area, FPU_MUL_S(ctx->f[0], 0.5f));
        b = g.ld32(b + 0x10u);
    }
    ctx->f[0] = area;
    ret(ctx, 0);
}
