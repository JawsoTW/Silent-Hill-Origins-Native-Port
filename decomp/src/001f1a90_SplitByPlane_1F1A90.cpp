// 0x1F1A90 SplitByPlane_1F1A90(mesh, plane): for each vertex in the list +0x2720 (next at +0, position +4..+0xC)
// stores its distance to the plane (nx, ny, nz, d) at +0x14 and its side at +0x10 (1 above, 0 on it, -1 below or
// NaN), counting the vertices more than 0.005 above and below. For each edge in the list +0x271C (next at +0, ends
// +4 / +8) normalizes the end-to-end vector on the stack (0x24EA20) and sets +0xC = the ends' side (the other's when
// one is 0, 2 when they differ). Returns 1 when all vertices are above (or none are below), -1 when all are below
// (or some are below and none above), else 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1F1A90, SplitByPlane_1F1A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), plane = arg(ctx, 1);
    Frame f(ctx, 0x90);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    int32_t total = 0, above = 0, below = 0, under = 0, over = 0;
    const float eps = asFloat(0x3BA3D70Au);
    for (uint32_t v = g.ld32(mesh + 0x2720u); v != 0; v = g.ld32(v), ++total)
    {
        setReg(ctx, 7, 1);
        setReg(ctx, 6, 0xFFFFFFFFu);
        const float y = FPU_MUL_S(g.ldf(v + 8u), g.ldf(plane + 4u));
        const float x = FPU_MUL_S(g.ldf(v + 4u), g.ldf(plane));
        const float z = FPU_MUL_S(g.ldf(v + 0xCu), g.ldf(plane + 8u));
        const float d = g.ldf(plane + 0xCu);
        const float dist = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(x, y), z), d);
        g.stf(v + 0x14u, dist);
        if (setCC(ctx, FPU_C_EQ_S(dist, 0.0f)))
            g.st32(v + 0x10u, 0);
        else if (setCC(ctx, FPU_C_LT_S(0.0f, dist)))
        {
            g.st32(v + 0x10u, 1);
            ++over;
        }
        else
        {
            g.st32(v + 0x10u, 0xFFFFFFFFu);
            ++under;
        }
        if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(dist, eps))))
            ++above;
        const float low = FPU_SUB_S(dist, eps);
        if (setCC(ctx, FPU_C_LT_S(low, 0.0f)))
            ++below;
        ctx->f[0] = low;
        ctx->f[1] = dist;
        ctx->f[2] = eps;
        ctx->f[3] = 0.0f;
        ctx->f[4] = d;
        ctx->f[5] = 0.0f;
    }
    const uint32_t dir = f.at(0);
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
    {
        for (uint32_t k = 4u; k <= 0xCu; k += 4u)
            g.stf(dir + k - 4u, FPU_SUB_S(g.ldf(g.ld32(e + 8u) + k), g.ldf(g.ld32(e + 4u) + k)));
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        const uint32_t sideB = g.ld32(g.ld32(e + 4u) + 0x10u);
        const uint32_t sideA = g.ld32(g.ld32(e + 8u) + 0x10u);
        if (sideB == 0)
            g.st32(e + 0xCu, sideA);
        else if (sideA == 0)
            g.st32(e + 0xCu, sideB);
        else
            g.st32(e + 0xCu, sideA != sideB ? 2u : sideA);
    }
    int32_t result;
    if (above == total)
        result = 1;
    else if (below == total)
        result = -1;
    else if (under != 0)
        result = over != 0 ? 0 : -1;
    else
        result = 1;
    ret(ctx, static_cast<uint32_t>(result));
}
