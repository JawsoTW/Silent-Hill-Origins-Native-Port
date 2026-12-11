// 0x17AC68 RayHitDistance(who, from, dir, len f12): with a who and its GetField80 (0x178E58) set, casts
// from .. from + dir * len (0x218558(that, from, &end, &hit), on the stack); returns in f0 the distance to the hit
// when there is one (len when the hit is at from itself or there is none), 0.0 without a who or field (v0 as the
// last call left it, or the bits of the offset's z after a hit)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x17AC68, RayHitDistance, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fromWhole = reg64(ctx, 5);
    const uint32_t from = arg(ctx, 1), dir = arg(ctx, 2);
    const float len = farg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    if (reg64(ctx, 4) == 0)
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x178E58u);
    const uint64_t field = reg64(ctx, 2);
    if (field == 0)
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    const uint32_t step = frame.at(0x40), end = frame.at(0x30), hit = frame.at(0);
    {
        const float z = FPU_MUL_S(g.ldf(dir + 8), len), x = FPU_MUL_S(g.ldf(dir + 0), len), y = FPU_MUL_S(g.ldf(dir + 4), len);
        g.stf(step + 0, x);
        g.stf(step + 4, y);
        g.stf(step + 8, z);
    }
    g.stf(end + 0, FPU_ADD_S(g.ldf(from + 0), g.ldf(step + 0)));
    g.stf(end + 4, FPU_ADD_S(g.ldf(from + 4), g.ldf(step + 4)));
    g.stf(end + 8, FPU_ADD_S(g.ldf(from + 8), g.ldf(step + 8)));
    setReg64(ctx, 4, field);
    setReg64(ctx, 5, fromWhole);
    setReg(ctx, 6, end);
    setReg(ctx, 7, hit);
    call(rdram, ctx, runtime, 0x218558u);
    ctx->f[0] = len;
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float fz = g.ldf(from + 8), fx = g.ldf(from + 0), fy = g.ldf(from + 4);
    const float dx = FPU_SUB_S(g.ldf(hit + 0), fx), dy = FPU_SUB_S(g.ldf(hit + 4), fy), dz = FPU_SUB_S(g.ldf(hit + 8), fz);
    const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    setReg(ctx, 2, asBits(dz)); // the game's last copy of the offset leaves its z in v0
    if (setCC(ctx, FPU_C_LT_S(0.0f, d2)))
        ctx->f[0] = FPU_SQRT_S(d2);
    retVoid(ctx);
}
