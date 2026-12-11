// 0x162530 Construct_162530(obj): Construct_13C168 (0x13C168)(obj), sets the vtables obj+0x34 = 0x693BC8 and +0x3C =
// 0x693BA8, clears the refs +0x1D2C / +0x1D34 (ClearRef (0x1FEF98)), takes the ref 0x6F8880 into obj+0x38
// (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0, 0x8000)), keeps obj in the word 0x338660, sets the tuning
// floats +0x1D08 ... +0x1D24 (0.5, 1.6, 20, 10, 0.6, 0.15, 30, 0.4) and clears a few words, fills 600 random points
// at +0x44 (12 bytes each, rand (0x316030) * 2^-31 per coordinate), clears the eight words +0x1D00 - 0x14 * k, sets
// +0x1D98 = -1.0, clears +0x1D04 / +0x1D94 / +0x1D9C, zeroes both refs (SetWord (0x1FEFE0)(ref, 0)) and sets +0x1D28.
// v0 = obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x162530, Construct_162530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    static const uint32_t kTuning[8] = {0x3F000000u, 0x3FCCCCCDu, 0x41A00000u, 0x41200000u,
                                        0x3F19999Au, 0x3E19999Au, 0x41F00000u, 0x3ECCCCCDu};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    const float kScale = fbits(0x30000000u); // 2^-31
    g.st32(obj + 0x34, 0x693BC8u);
    g.st32(obj + 0x3C, 0x693BA8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x1D2C});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x1D34});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(0x338660u, obj);
    for (uint32_t k = 0; k < 8; ++k)
    {
        ctx->f[k] = fbits(kTuning[k]);
        g.stf(obj + 0x1D08 + 4 * k, ctx->f[k]);
    }
    for (const uint32_t off : {0x1D3Cu, 0x1D4Cu, 0x1D50u, 0x1D54u, 0x1DA0u, 0x1DA4u, 0x1DA8u})
        g.st32(obj + off, 0);
    for (uint32_t point = obj + 0x44, k = 0; k < 600; ++k, point += 12)
        for (uint32_t c = 0; c < 3; ++c)
        {
            ctx->f[0] = mul_s(cvtsw(call(rdram, ctx, runtime, 0x316030u)), kScale);
            g.stf(point + 4 * c, ctx->f[0]);
        }
    for (uint32_t k = 0; k < 8; ++k)
        g.st32(obj + 0x1D00 - 0x14 * k, 0);
    ctx->f[0] = -1.0f;
    g.st32(obj + 0x1D04, 0);
    g.st32(obj + 0x1D94, 0);
    g.st32(obj + 0x1D9C, 0);
    g.stf(obj + 0x1D98, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x1D2C, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x1D34, 0});
    g.st32(obj + 0x1D28, 1);
    setReg(ctx, 3, 1);
    ret(ctx, obj);
}
