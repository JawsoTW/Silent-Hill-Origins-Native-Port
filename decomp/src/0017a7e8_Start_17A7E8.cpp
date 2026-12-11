// 0x17A7E8 Start_17A7E8(obj, info): v0 = 0 while obj+0x24 is clear and HasNonZero10_6B4120 (0x1EF8E0) says
// something is busy. Unless IsOne1C (0x1EFC20)(the word 0x6B4120) or obj+0x34 is clear, releases the ref 0x6CBD10
// when live (NotifyAndRelease (0x1FF460)({ref, 0})) and, when the box's second word stays 0, clears obj+0x38 and
// returns 0. Then by info+0x14 (jump table 0x696EE0): 0 / 1 func_1EFD78 (0x1EFD78)(0x6B4120's word, 0, 1, 0;
// f12 = 1.0 / info+0x18 as a float), 2-4 ResetSend6BF8C0 (0x1EFB90)(0x6B4120's word); clears obj+0x34, sets
// obj+0x38 and returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x17A7E8, Start_17A7E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    if (g.ld32(obj + 0x24) == 0 && call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        return ret(ctx, 0u);
    const float rate = cvtsw(g.ld32(info + 0x18));
    const float scale = div_s(1.0f, rate);
    constexpr uint32_t kSender = 0x6B4120u;
    uint32_t started = 1;
    if (call(rdram, ctx, runtime, 0x1EFC20u, {g.ld32(kSender)}) == 0 && g.ld32(obj + 0x34) != 0)
    {
        const uint32_t box = frame.at(0), ref = g.ld32(0x6CBD10u);
        g.st32(box, ref);
        g.st32(box + 4, 0);
        if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {box});
        started = g.ld32(box + 4) != 0 ? 1u : 0u;
        if (started == 0)
        {
            g.st32(obj + 0x38, 0);
            return ret(ctx, 0u);
        }
    }
    switch (g.ld32(info + 0x14))
    {
    case 0:
    case 1:
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(kSender), 0, 1, 0});
        break;
    case 2:
    case 3:
    case 4: call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(kSender)}); break;
    default: break;
    }
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x38, 1);
    ret(ctx, started);
}
