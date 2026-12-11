// 0x2B39B8 PolynomialRoots_2B39B8(roots, degree, coeffs, lo f12, hi f13): the real roots of the polynomial
// coeffs[0] + coeffs[1] x + ... in [lo, hi], in increasing order, into roots; returns how many. Leading zero
// coefficients are dropped first (none left: 0). The derivatives are written after coeffs (degree + 1 floats each,
// down to the linear one), whose root (-c0 / c1) is kept when inside [lo, hi]. Each higher one in turn is then
// solved between lo, the roots found for its derivative and hi: a root found exactly is kept; a sign change is
// refined from the midpoint by up to 23 steps of Newton's method, or bisection when the Newton step would leave
// the bracket, until the step's square is below x^2 times a small constant (gp -0x7ED8 inside, gp -0x7ED4 for the
// last interval). The roots array is reused in place for each degree.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B39B8, PolynomialRoots_2B39B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t roots = arg(ctx, 0);
    int32_t n = static_cast<int32_t>(arg(ctx, 1));
    uint32_t poly = arg(ctx, 2);
    const float lo = farg(ctx, 0), hi = farg(ctx, 1);
    float f0 = ctx->f[0]; // f0 as the game leaves it (the kit compares it)
    auto el = [&](uint32_t arr, int32_t k) { return arr + 4 * static_cast<uint32_t>(k); };
    auto finish = [&](int32_t count) {
        ctx->f[0] = f0;
        ret(ctx, static_cast<uint32_t>(count));
    };
    // leading zero coefficients
    if (n == 0)
    {
        finish(0);
        return;
    }
    f0 = g.ldf(el(poly, n));
    while (setCC(ctx, FPU_C_EQ_S(f0, 0.0f)))
    {
        if (--n == 0)
        {
            finish(0);
            return;
        }
        f0 = g.ldf(el(poly, n));
    }
    // the derivatives, each after the one before (n + 1 floats apart)
    const uint32_t stride = 4 * static_cast<uint32_t>(n) + 4;
    if (n - 1 > 0)
    {
        uint32_t prev = poly;
        for (int32_t j = 1; j <= n - 1; ++j)
        {
            poly += stride;
            for (int32_t k = 1; k <= n - j + 1; ++k)
            {
                f0 = FPU_CVT_S_W(k);
                g.stf(el(poly, k - 1), FPU_MUL_S(g.ldf(el(prev, k)), f0));
            }
            prev = poly;
        }
    }
    // the linear one's root
    f0 = FPU_DIV_S(FPU_NEG_S(g.ldf(poly)), g.ldf(poly + 4));
    int32_t count = 0;
    if (setCC(ctx, FPU_C_LE_S(lo, f0)) && setCC(ctx, FPU_C_LE_S(f0, hi)))
    {
        g.stf(roots, f0);
        count = 1;
    }
    if (n < 2)
    {
        finish(count);
        return;
    }
    for (int32_t d = 2; d <= n; ++d)
    {
        const uint32_t deriv = poly;
        poly = deriv - stride;
        auto horner = [&](uint32_t arr, int32_t deg, float x) {
            float p = g.ldf(el(arr, deg));
            for (int32_t k = deg - 1; k >= 0; --k)
            {
                f0 = FPU_MUL_S(p, x);
                p = FPU_ADD_S(f0, g.ldf(el(arr, k)));
            }
            return p;
        };
        // the root in [a, b] where p changes sign (pa pb = product < 0)
        auto refine = [&](float a, float b, float pa, float pb, float product, int32_t epsAt) {
            f0 = FPU_ADD_S(a, b);
            const bool backward = setCC(ctx, FPU_C_LT_S(b, a));
            float x = FPU_MUL_S(f0, 0.5f);
            if (backward || setCC(ctx, FPU_C_LE_S(0.0f, product)))
                return x;
            const float eps = g.ldf(reg(ctx, 28) + static_cast<uint32_t>(epsAt));
            for (int32_t left = 23;;)
            {
                const float px = horner(poly, d, x);
                f0 = FPU_MUL_S(px, pa);
                if (setCC(ctx, FPU_C_LT_S(f0, 0.0f)))
                {
                    b = x;
                    pb = px;
                }
                else
                {
                    f0 = FPU_MUL_S(px, pb);
                    if (!setCC(ctx, FPU_C_LT_S(f0, 0.0f)))
                        return x;
                    a = x;
                    pa = px;
                }
                const float dx = FPU_SUB_S(x, a);
                const float slope = horner(deriv, d - 1, x);
                const bool up = setCC(ctx, FPU_C_LT_S(0.0f, slope));
                f0 = FPU_SUB_S(FPU_MUL_S(dx, slope), px);
                // Newton's step when it stays inside [a, b], else bisection
                bool newton = false;
                bool second;
                if (setCC(ctx, FPU_C_LT_S(0.0f, f0)))
                    second = up;
                else
                    second = !up;
                if (second)
                {
                    f0 = FPU_SUB_S(b, x);
                    f0 = FPU_ADD_S(FPU_MUL_S(f0, slope), px);
                    newton = setCC(ctx, FPU_C_LT_S(0.0f, f0)) ? up : !up;
                }
                if (newton)
                    f0 = FPU_SUB_S(x, FPU_DIV_S(px, slope));
                else
                    f0 = FPU_MUL_S(FPU_ADD_S(a, b), 0.5f);
                const float step = FPU_SUB_S(f0, x);
                x = f0;
                f0 = FPU_MUL_S(x, x);
                const float step2 = FPU_MUL_S(step, step);
                f0 = FPU_MUL_S(f0, eps);
                if (setCC(ctx, FPU_C_LT_S(step2, f0)) || --left == 0)
                    return x;
            }
        };
        int32_t found = 0;
        float left = lo, pLeft = horner(poly, d, lo);
        for (int32_t i = 0; i < count; ++i)
        {
            const float x = g.ldf(el(roots, i));
            const float px = horner(poly, d, x);
            if (setCC(ctx, FPU_C_EQ_S(px, 0.0f)))
                g.stf(el(roots, found++), x);
            else
            {
                const float product = FPU_MUL_S(pLeft, px);
                if (setCC(ctx, FPU_C_LT_S(product, 0.0f)))
                    g.stf(el(roots, found++), refine(left, x, pLeft, px, product, -0x7ED8));
            }
            left = x;
            pLeft = px;
        }
        const float pHi = horner(poly, d, hi);
        const float product = FPU_MUL_S(pLeft, pHi);
        if (setCC(ctx, FPU_C_LT_S(product, 0.0f)))
            g.stf(el(roots, found++), refine(left, hi, pLeft, pHi, product, -0x7ED4));
        count = found;
    }
    finish(count);
}
