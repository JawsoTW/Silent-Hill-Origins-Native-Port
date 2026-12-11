// 0x194018 FeedPadToHud_194018(pad): with the hud 0x339168, passes the pad state to it as inputs (func_1B14E8
// (0x1B14E8)(hud, input) with the value in f12): the button word pad+0x44 masked by 0x40 / 0x10 / 0x80 / 0x20 /
// 0x1000 / 0x4000 / 0x8000 / 0x2000 / 0x800 / 0x100 / 4 / 8 as inputs 0-11 (as floats), then each stick's two bytes
// (pad+0x4C / +0x4D, then +0x4E / +0x4F) as (128 - b) / 128 squared with its sign kept, x as input 0xD and y as 0xC.
// Returns the last answer (0x340000 without a hud, the lui left in v0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x194018, FeedPadToHud_194018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pad = arg(ctx, 0);
    const uint32_t hud = g.ld32(0x339168u);
    if (hud == 0)
        return ret(ctx, 0x340000u);
    const Frame frame(ctx, 0x40);
    const auto input = [&](uint32_t which, float value) {
        ctx->f[12] = value;
        return call(rdram, ctx, runtime, 0x1B14E8u, {hud, which});
    };

    // PS2RECOMP-QUIRK: cvt.s.w / sub.s / mul.s / neg.s and c.lt.s go through the recompiler's FPU helpers.
    static const uint32_t kButtons[12] = {0x40, 0x10, 0x80, 0x20, 0x1000, 0x4000, 0x8000, 0x2000, 0x800, 0x100, 4, 8};
    for (uint32_t k = 0; k < 12; ++k)
        input(k, cvtsw(int32_t(g.ld32(pad + 0x44) & kButtons[k])));

    // a stick byte as (128 - b) / 128, squared with its sign kept
    const auto axis = [&](uint32_t at) {
        const float centred = mul_s(sub_s(fbits(0x43000000u), cvtsw(int32_t(g.ld8(at)))), fbits(0x3C000000u));
        return lt_s(0.0f, centred) ? mul_s(centred, centred) : neg_s(mul_s(centred, centred));
    };
    uint32_t answer = 0;
    for (uint32_t stick = pad + 0x4C; stick <= pad + 0x4E; stick += 2)
    {
        const float x = axis(stick);
        const float y = axis(stick + 1);
        input(0xD, x);
        answer = input(0xC, y);
    }
    ret(ctx, answer);
}
