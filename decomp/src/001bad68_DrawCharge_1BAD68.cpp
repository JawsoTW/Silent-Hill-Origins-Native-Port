// 0x1BAD68 DrawCharge_1BAD68(obj, item, size): picks the bar colour from the word at 0x69D560 (alpha 0xFF when +0x10
// is set, else 0x80): item type 10 (+0x54) is gold (EC D1 1B) with style 0x1B4010(+0x334); otherwise the charge
// +0x58 / +0x304 as a percent is green (1D CC 00) from 80, amber (B7 75 28) from 30, else red (A6 35 35), with style
// 0x1B4010(+0x330). Then draws it: clears a 0x100-byte command at sp+0x20, 0x1B38A8(cmd, colour, 1) with
// f12/f13 = the point at 0x69D788, f14/f15 = 16, f16 = the scale at 0x730FE0, f17 = size, f18/f19 = 0 and 1.0 at
// sp+0 and sp+8, and 0x1B3FE0(cmd, 4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The style call sees a2 = obj, a3 = the colour word and t2 = its address, left over from the colour copy.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BAD68, DrawCharge_1BAD68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const float size = ctx->f[12];
    Frame f(ctx, 0x150);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x130u), q[0]);
        g.st64(f.at(0x138u), q[1]);
        g.st64(f.at(0x120u), reg64(ctx, 31));
        g.stf(f.at(0x140u), ctx->f[20]);
    }
    const uint32_t colour = f.at(0x10u);
    const uint32_t baseColour = g.ld32(0x69D560u);
    g.st32(colour, baseColour);
    g.st8(colour + 3u, g.ld32(obj + 0x10u) != 0 ? 0xFFu : 0x80u);
    auto setRgb = [&](uint8_t r, uint8_t gr, uint8_t b) { g.st8(colour, r); g.st8(colour + 1u, gr); g.st8(colour + 2u, b); };
    setReg(ctx, 10, 0x69D560u);
    if (g.ld32(item + 0x54u) == 10)
    {
        setRgb(0xEC, 0xD1, 0x1B);
        call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(obj + 0x334u), 0x1Bu, obj, baseColour});
    }
    else
    {
        const float charge = static_cast<float>(static_cast<int32_t>(g.ld32(item + 0x58u)));
        const float full = static_cast<float>(g.ld32(obj + 0x304u));
        const float percent = FPU_MUL_S(FPU_DIV_S(charge, full), 100.0f);
        if (setCC(ctx, FPU_C_LE_S(80.0f, percent)))
            setRgb(0x1D, 0xCC, 0x00);
        else if (setCC(ctx, FPU_C_LT_S(percent, 80.0f)) && setCC(ctx, FPU_C_LE_S(30.0f, percent)))
            setRgb(0xB7, 0x75, 0x28);
        else
            setRgb(0xA6, 0x35, 0x35);
        call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(obj + 0x330u), item, obj, baseColour});
    }
    const uint32_t cmd = f.at(0x20u);
    call(rdram, ctx, runtime, 0x3124F4u, {cmd, 0, 0x100u});
    g.stf(f.at(0x8u), 1.0f);
    g.stf(f.at(0x0u), 1.0f);
    ctx->f[12] = g.ldf(0x69D788u);
    ctx->f[13] = g.ldf(0x69D78Cu);
    ctx->f[14] = 16.0f;
    ctx->f[15] = 16.0f;
    ctx->f[16] = g.ldf(0x730FE0u);
    ctx->f[17] = size;
    ctx->f[18] = 0.0f;
    ctx->f[19] = 0.0f;
    call(rdram, ctx, runtime, 0x1B38A8u, {cmd, colour, 1});
    call(rdram, ctx, runtime, 0x1B3FE0u, {cmd, 4});
    retVoid(ctx);
}
