// 0x2B33C0 DiagonalizeSymmetric3_2B33C0(a, v, sweeps, tolerance f12): Jacobi eigenvalue sweeps on the symmetric
// 3x3 float matrix a (rows 12 bytes apart): v (rows 16 bytes apart) starts as the identity; while the squared
// lower off-diagonal terms (a10, a20, a21) add up to more than tolerance^2 times the smallest squared diagonal
// term (of a00, a11, a22: a22 against the smaller of the other two) and sweeps are left, each pair p > q is
// rotated away: theta = (aqq - app) / 2 / apq, t = 1 / (theta + sqrt(theta^2 + 1)) (theta > 0) or -1 /
// (sqrt(theta^2 + 1) - theta), c = 1 / sqrt(t^2 + 1), s = c t (c = 1, s = 0 when apq is 0), applied to v's
// columns, a's columns and a's rows (RotateColumns_2B3260, RotateRows_2B3310). Returns the sweeps left (0 when
// they ran out); f0 is the last threshold.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B33C0, DiagonalizeSymmetric3_2B33C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), v = arg(ctx, 1);
    uint32_t left = arg(ctx, 2);
    const float tolerance = farg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const float tol2 = FPU_MUL_S(tolerance, tolerance);
    g.stf(v + 0x4, 0.0f);
    g.stf(v + 0x0, 1.0f);
    g.stf(v + 0x20, 1.0f);
    g.stf(v + 0x10, 1.0f);
    for (const uint32_t o : {0x1Cu, 0x18u, 0xCu, 0x14u, 0x8u})
        g.stf(v + o, 0.0f);
    auto el = [&](uint32_t row, uint32_t col) { return a + 0xC * row + 4 * col; };
    for (;;)
    {
        // the squared off-diagonal sum against tolerance^2 times the smallest squared diagonal term
        const float a10 = g.ldf(el(1, 0)), a20 = g.ldf(el(2, 0)), a00 = g.ldf(el(0, 0)), a11 = g.ldf(el(1, 1));
        const float a21 = g.ldf(el(2, 1));
        const float off = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(a10, a10), FPU_MUL_S(a20, a20)), FPU_MUL_S(a21, a21));
        const float d0 = FPU_MUL_S(a00, a00), d1 = FPU_MUL_S(a11, a11);
        const float a22 = g.ldf(el(2, 2));
        const float smallest = setCC(ctx, FPU_C_LT_S(d0, d1)) ? FPU_MIN_S(FPU_MUL_S(a22, a22), d0)
                                                            : FPU_MIN_S(FPU_MUL_S(a22, a22), d1);
        const float threshold = FPU_MUL_S(tol2, smallest);
        ctx->f[0] = threshold;
        if (!setCC(ctx, FPU_C_LT_S(threshold, off)) || left == 0)
            break;
        g.st32(at(0xC), --left);
        for (uint32_t p = 1; p < 3; ++p)
        {
            g.st32(at(8), p + 1);
            for (uint32_t q = 0; q < p; ++q)
            {
                const float apq = g.ldf(el(p, q));
                g.stf(at(4), 1.0f);
                g.st32(at(0), 0);
                if (!setCC(ctx, FPU_C_EQ_S(apq, 0.0f)))
                {
                    const float theta = FPU_DIV_S(FPU_MUL_S(FPU_SUB_S(g.ldf(el(q, q)), g.ldf(el(p, p))), 0.5f), apq);
                    const float root = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(theta, theta), 1.0f));
                    const float t = setCC(ctx, FPU_C_LT_S(g.ldf(at(0)), theta)) ? FPU_DIV_S(1.0f, FPU_ADD_S(theta, root))
                                                                                : FPU_DIV_S(-1.0f, FPU_SUB_S(root, theta));
                    const float c = FPU_DIV_S(1.0f, FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(t, t), 1.0f)));
                    g.stf(at(4), c);
                    g.stf(at(0), FPU_MUL_S(c, t));
                }
                for (const uint32_t m : {v, a})
                {
                    ctx->f[12] = g.ldf(at(4));
                    ctx->f[13] = g.ldf(at(0));
                    call(rdram, ctx, runtime, 0x2B3260u, {m, p, q});
                }
                ctx->f[12] = g.ldf(at(4));
                ctx->f[13] = g.ldf(at(0));
                call(rdram, ctx, runtime, 0x2B3310u, {a, p, q});
            }
        }
    }
    ret(ctx, left);
}
