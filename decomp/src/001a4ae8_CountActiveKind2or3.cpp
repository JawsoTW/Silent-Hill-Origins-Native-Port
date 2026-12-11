// 0x1A4AE8 CountActiveKind2or3(obj): counts the non-null entries of obj's array (count at +8, pointers from +0xC)
// whose float +0xC1C is > 0 and word +0x2850 is 2 or 3. f0 is left as the last float read, f1 as 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A4AE8, CountActiveKind2or3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 8u);
    uint32_t count = 0;
    if (n == 0)
        return ret(ctx, 0);
    ctx->f[1] = 0.0f;
    uint32_t p = obj + 0xCu;
    for (uint32_t k = 0; k < n; ++k, p += 4)
    {
        const uint32_t e = g.ld32(p);
        if (e == 0)
            continue;
        const float f = g.ldf(e + 0xC1Cu);
        ctx->f[0] = f;
        if (FPU_C_OLT_S(0.0f, f) && !(1u < g.ld32(e + 0x2850u) - 2u))
            ++count;
    }
    ret(ctx, count);
}
