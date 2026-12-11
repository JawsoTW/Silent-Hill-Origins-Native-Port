// 0x151FE0 ApplyTags_151FE0(obj): with a current object (GetCurrent702D34 (0x216EA0)(0)) applies the tag named
// 0x692460 (HashNameNoCase_1F36B8 (0x1F3648)) at 0x338548 with 0x6924E8 (ApplyWithTag (0x2173B0)(current, hash,
// at, text, 1; f12 = 0x33853C)), then the two tags named by the words 0x338598 / 0x3385A0 at a copy of the
// position 0x3385A8, with the 4-byte text 0x6924F0 (0x6924F8 for the one obj+0xC picks) and f12 = 0x338540,
// moving the position's y down by twice 0x338540 after each. v0 = 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x151FE0, ApplyTags_151FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0});
    if (current == 0)
        return ret(ctx, 0u);
    const uint32_t titleHash = call(rdram, ctx, runtime, 0x1F3648u, {0x692460u, 0});
    ctx->f[12] = g.ldf(0x33853Cu);
    call(rdram, ctx, runtime, 0x2173B0u, {current, titleHash, 0x338548u, 0x6924E8u, 1});
    const uint32_t pos = frame.at(0), text = frame.at(0x10);
    g.stu64(pos, g.ldu64(0x3385A8u));
    g.stu64(pos + 8, g.ldu64(0x3385B0u));
    auto copy4 = [&](uint32_t from) {
        for (uint32_t k = 0; k < 4; ++k)
            g.st8(text + k, g.ld8(from + k));
    };
    uint32_t nameSlot = 0x338598u;
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t picked = g.ld32(obj + 0xC);
        copy4(0x6924F0u);
        if (i == picked)
            copy4(0x6924F8u);
        const uint32_t hash = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(nameSlot), 0});
        nameSlot += 8;
        ctx->f[12] = g.ldf(0x338540u);
        call(rdram, ctx, runtime, 0x2173B0u, {current, hash, pos, text, 1});
        const float step = add_s(g.ldf(0x338540u), g.ldf(0x338540u));
        const float y = add_s(g.ldf(pos + 4), step);
        g.stf(pos + 4, y);
        ctx->f[0] = step;
        ctx->f[1] = y;
    }
    ret(ctx, 0u);
}
