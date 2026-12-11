// 0x1AC208 NearestOnPath_1AC208(out, path, pos): for each segment 1 .. count-1 (count at +0x1060) asks
// 0x1ABCA8(&point, path, pos, i, &t, &u) for the point nearest to pos and keeps the closest (squared distance
// below 1e9). Copies the kept point (12 bytes; left as the stack had it when none was kept) to out and returns out.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AC208, NearestOnPath_1AC208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), path = arg(ctx, 1), pos = arg(ctx, 2);
    Frame f(ctx, 0xC0);
    g.st64(f.at(0x50u), reg64(ctx, 31)); // the prologue's saves, which 0x1ABCA8 sees next to t and u
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t at[5] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    g.stf(f.at(0xB0u), ctx->f[20]);
    const uint32_t best = f.at(0), point = f.at(0x10u), diff = f.at(0x30u), copy = f.at(0x20u);
    float bestDist = asFloat(0x4E6E6B28u);
    if (g.ld32(path + 0x1060u) - 1u != 0)
    {
        uint32_t i = 1;
        do
        {
            g.st32(f.at(0x40u), 0);
            call(rdram, ctx, runtime, 0x1ABCA8u, {point, path, pos, i, f.at(0x40u), f.at(0x44u)});
            g.stf(diff, FPU_SUB_S(g.ldf(point), g.ldf(pos)));
            g.stf(diff + 4u, FPU_SUB_S(g.ldf(point + 4u), g.ldf(pos + 4u)));
            g.stf(diff + 8u, FPU_SUB_S(g.ldf(point + 8u), g.ldf(pos + 8u)));
            g.st64(copy, g.ld64(diff));
            g.st32(copy + 8u, g.ld32(diff + 8u));
            const float dx = g.ldf(copy), dy = g.ldf(copy + 4u), dz = g.ldf(copy + 8u);
            const float dz2 = FPU_MUL_S(dz, dz);
            const float dist = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), dz2);
            ctx->f[0] = dz2;
            ctx->f[1] = dist;
            if (FPU_C_OLT_S(dist, bestDist))
            {
                g.st64(best, g.ld64(point));
                g.st32(best + 8u, g.ld32(point + 8u));
                bestDist = dist;
            }
            ++i;
        } while (!(g.ld32(path + 0x1060u) - 1u < i));
    }
    g.st64(out, g.ld64(best));
    g.st32(out + 8u, g.ld32(best + 8u));
    ret(ctx, out);
}
