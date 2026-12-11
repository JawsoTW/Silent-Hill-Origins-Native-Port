// 0x15A6A0 SortPairsByDepth(obj): the array obj->+0x364 of obj->+0x298 pairs {a +0, b +4} (pointers to
// things with a float at +0x1C): first each pair is put in order (swapped when b's float < a's); then for each
// position it looks for the smallest float among the first pointers after it, but (as the game does) does not keep
// where it was and swaps the pair with the one just past the end of the array instead; v0 = the last pair it
// moved, f0 = the last float it read
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x15A6A0, SortPairsByDepth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    int32_t n = static_cast<int32_t>(g.ld32(obj + 0x298));
    const uint32_t arr = g.ld32(obj + 0x364);
    float f0 = ctx->f[0];
    if (n > 0)
    {
        for (uint32_t e = arr; n > 0; e += 8)
        {
            const uint32_t a = g.ld32(e), b = g.ld32(e + 4);
            const float fa = g.ldf(a + 0x1C);
            f0 = g.ldf(b + 0x1C);
            --n;
            if (setCC(ctx, FPU_C_LT_S(f0, fa)))
            {
                g.st32(e, b);
                g.st32(e + 4, a);
            }
        }
        n = static_cast<int32_t>(g.ld32(obj + 0x298));
    }
    uint32_t p = g.ld32(obj + 0x364);
    if (n <= 0)
    {
        ctx->f[0] = f0;
        retVoid(ctx);
        return;
    }
    uint64_t moved = 0;
    for (int32_t left = n; left > 0;)
    {
        float best = g.ldf(g.ld32(p) + 0x1C);
        const int32_t rest = left - 1;
        uint32_t q = p + 8;
        const uint32_t next = q;
        for (int32_t k = rest; k > 0; --k, q += 8)
        {
            f0 = g.ldf(g.ld32(q) + 0x1C);
            if (setCC(ctx, FPU_C_LT_S(f0, best)))
                best = f0;
        }
        moved = g.ldu64(p);
        g.stu64(p, g.ldu64(q));
        g.stu64(q, moved);
        left = rest;
        p = next;
    }
    ctx->f[0] = f0;
    setReg64(ctx, 2, moved);
    retVoid(ctx);
}
