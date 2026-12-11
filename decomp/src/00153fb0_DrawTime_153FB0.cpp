// 0x153FB0 DrawTime_153FB0(obj): sets nine render states through the function at 0x730FD8+0x10 ((9,2) (2,3) (14,0)
// (6,0) (8,0) (12,1) (7,2) (10,5) (11,6)), splits the seconds obj+0x44 into minutes (floorf (0x26C4A8) of / 60,
// at most 9999999) and the seconds left (stored back in obj+0x44), prints both with 0x6927B8 into a cleared 0x16-byte
// buffer (sprintfWide (0x314E00)) and draws it on the current object (GetCurrent702D34 (0x216EA0)(0)) with the tag
// 0x692850 and the 4-byte text 0x692848 (ApplyWithTag (0x2173B0)(current, text, tag, &style, 0; f12 = 9.0)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x153FB0, DrawTime_153FB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kRenderStates = 0x730FD8u;
    constexpr uint32_t kStates[9][2] = {{9, 2}, {2, 3}, {14, 0}, {6, 0}, {8, 0}, {12, 1}, {7, 2}, {10, 5}, {11, 6}};
    for (const auto &state : kStates)
        call(rdram, ctx, runtime, g.ld32(kRenderStates + 0x10), {state[0], state[1]});
    const uint32_t text = frame.at(0), style = frame.at(0x20);
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x16});
    constexpr float kMinute = 60.0f;
    ctx->f[12] = div_s(g.ldf(obj + 0x44), kMinute);
    call(rdram, ctx, runtime, 0x26C4A8u);
    int32_t minutes = cvtws(ctx->f[0]);
    if (minutes > 9999999)
        minutes = 9999999;
    const float seconds = sub_s(g.ldf(obj + 0x44), mul_s(cvtsw(minutes), kMinute));
    g.stf(obj + 0x44, seconds);
    ctx->f[12] = seconds;
    call(rdram, ctx, runtime, 0x26C4A8u);
    const int32_t wholeSeconds = cvtws(ctx->f[0]);
    std::memcpy(&ctx->f[1], &wholeSeconds, 4);
    call(rdram, ctx, runtime, 0x314E00u, {text, 0x6927B8u, static_cast<uint32_t>(minutes), static_cast<uint32_t>(wholeSeconds)});
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0});
    for (uint32_t k = 0; k < 4; ++k)
        g.st8(style + k, g.ld8(0x692848u + k));
    setReg(ctx, 7, style);
    if (current == 0)
        return ret(ctx, 0x690000u);
    ctx->f[12] = 9.0f;
    call(rdram, ctx, runtime, 0x2173B0u, {current, text, 0x692850u, style, 0});
    retVoid(ctx);
}
