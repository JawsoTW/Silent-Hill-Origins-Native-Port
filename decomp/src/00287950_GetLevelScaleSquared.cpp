// 0x287950 GetLevelScaleSquared(): the cached squared length (0x7063B0 + 0x700, valid when +0x704 is set) of the
// vector (+0x614 / +0x61C * +0x6F8 * +0x6FC, 0, 0) transformed by the matrix at +0x670 (0x24EC28, after 0x287680
// brings it up to date); returns 1 with the value in f0 after working it out, or 0x700000 (the game's leftover v0) with
// the cached value.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x287950, GetLevelScaleSquared, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: the vector is at its +0
    constexpr uint32_t kBase = 0x7063B0u;
    if (g.ld32(kBase + 0x704u) != 0)
    {
        ctx->f[0] = g.ldf(kBase + 0x700u);
        return ret(ctx, 0x700000u);
    }
    call(rdram, ctx, runtime, 0x287680u);
    const uint32_t v = stackFrame.at(0);
    const float x = mul_s(mul_s(div_s(g.ldf(kBase + 0x614u), g.ldf(kBase + 0x61Cu)), g.ldf(kBase + 0x6F8u)),
                          g.ldf(kBase + 0x6FCu));
    g.st32(v + 4u, 0);
    g.st32(v + 8u, 0);
    g.stf(v, x);
    ctx->f[0] = x;
    ctx->f[1] = g.ldf(kBase + 0x61Cu);
    ctx->f[2] = g.ldf(kBase + 0x6FCu);
    ctx->f[3] = g.ldf(kBase + 0x6F8u);
    call(rdram, ctx, runtime, 0x24EC28u, {v, v, kBase + 0x670u});
    const float tx = g.ldf(v), ty = g.ldf(v + 4u), tz = g.ldf(v + 8u);
    const float length2 = add_s(add_s(mul_s(tx, tx), mul_s(ty, ty)), mul_s(tz, tz));
    g.st32(kBase + 0x704u, 1);
    g.stf(kBase + 0x700u, length2);
    ctx->f[0] = g.ldf(kBase + 0x700u);
    return ret(ctx, 1);
}
