// 0x1E7CB8 MakeBasis_1E7CB8(n, v, u): two axes at right angles to direction n: u = n x A and v = n x B for the fixed
// axes A = 0x6A1D18 and B = 0x6A1D28 (x, y, z). The longer one (by |length^2|; v when u is shorter) is normalized
// (0x24EA20) and the other is rebuilt as that one x n.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E7CB8, MakeBasis_1E7CB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0), v = arg(ctx, 1), u = arg(ctx, 2);
    auto cross = [&](uint32_t to, uint32_t a, uint32_t b) // to = a x b, in the game's order of operations
    {
        g.stf(to, FPU_SUB_S(FPU_MUL_S(g.ldf(a + 4u), g.ldf(b + 8u)), FPU_MUL_S(g.ldf(a + 8u), g.ldf(b + 4u))));
        g.stf(to + 4u, FPU_SUB_S(FPU_MUL_S(g.ldf(a + 8u), g.ldf(b)), FPU_MUL_S(g.ldf(a), g.ldf(b + 8u))));
        const float zb = FPU_MUL_S(g.ldf(a + 4u), g.ldf(b));
        const float za = FPU_MUL_S(g.ldf(a), g.ldf(b + 4u));
        ctx->f[0] = FPU_SUB_S(za, zb);
        ctx->f[1] = zb;
        ctx->f[2] = g.ldf(b + 4u);
        ctx->f[3] = g.ldf(b);
        g.stf(to + 8u, ctx->f[0]);
    };
    const float nx = g.ldf(n), ny = g.ldf(n + 4u), nz = g.ldf(n + 8u);
    const uint32_t A = 0x6A1D18u, B = 0x6A1D28u;
    g.stf(u, FPU_SUB_S(FPU_MUL_S(ny, g.ldf(A + 8u)), FPU_MUL_S(nz, g.ldf(A + 4u))));
    g.stf(u + 4u, FPU_SUB_S(FPU_MUL_S(g.ldf(n + 8u), g.ldf(A)), FPU_MUL_S(g.ldf(n), g.ldf(A + 8u))));
    g.stf(u + 8u, FPU_SUB_S(FPU_MUL_S(g.ldf(n), g.ldf(A + 4u)), FPU_MUL_S(g.ldf(n + 4u), g.ldf(A))));
    const float vx = FPU_SUB_S(FPU_MUL_S(g.ldf(n + 4u), g.ldf(B + 8u)), FPU_MUL_S(g.ldf(n + 8u), g.ldf(B + 4u)));
    g.stf(v, vx);
    const float vy = FPU_SUB_S(FPU_MUL_S(g.ldf(n + 8u), g.ldf(B)), FPU_MUL_S(g.ldf(n), g.ldf(B + 8u)));
    g.stf(v + 4u, vy);
    const float vz = FPU_SUB_S(FPU_MUL_S(g.ldf(n), g.ldf(B + 4u)), FPU_MUL_S(g.ldf(n + 4u), g.ldf(B)));
    g.stf(v + 8u, vz);
    (void)nx; (void)ny; (void)nz;
    float lenU = FPU_MUL_S(g.ldf(u), g.ldf(u));
    const float lenV0 = FPU_MUL_S(vx, vx);
    lenU = FPU_ADD_S(FPU_ADD_S(lenU, FPU_MUL_S(g.ldf(u + 4u), g.ldf(u + 4u))), FPU_MUL_S(g.ldf(u + 8u), g.ldf(u + 8u)));
    const float lenV = FPU_ADD_S(FPU_ADD_S(lenV0, FPU_MUL_S(vy, vy)), FPU_MUL_S(vz, vz));
    if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(lenU), FPU_ABS_S(lenV))))
    {
        call(rdram, ctx, runtime, 0x24EA20u, {v});
        cross(u, v, n);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24EA20u, {u, u});
        cross(v, u, n);
    }
    retVoid(ctx); // v0 as 0x24EA20 left it
}
