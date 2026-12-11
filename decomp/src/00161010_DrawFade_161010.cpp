// 0x161010 DrawFade_161010(fade): when the colour's alpha (byte +0x17) is set, saves render states 0xA, 0xB, 0x14,
// 0xC, 8, 6, 0xE (get hook 0x730FEC), sets them to 5, 6, 1, 1, 0, 0, 0 and state 1 to 0 (set hook 0x730FE8),
// draws a quad of four 0x40-byte vertices (position, 1, colour bytes +0x14..+0x17 as floats) over (0, 0) to
// (+0x1C, +0x20) (integers) with the draw hook 0x730FF8 (4, quad, 4), and puts the saved states back. Returns the
// last hook's answer (0 with no alpha).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x161010, DrawFade_161010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const Frame frame(ctx, 0x150);
    const uint32_t quad = frame.at(0), saved = frame.at(0x100);
    const uint32_t getState = 0x730FECu, setState = 0x730FE8u, draw = 0x730FF8u;
    static const uint32_t kStates[7] = {0xA, 0xB, 0x14, 0xC, 8, 6, 0xE};
    static const uint32_t kValues[7] = {5, 6, 1, 1, 0, 0, 0};

    if (g.ld8(fade + 0x17) == 0)
        return ret(ctx, 0);
    for (uint32_t k = 0; k < 7; ++k)
        g.st32(saved + 4 * k, 0);
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(getState), {kStates[k], saved + 4 * k});
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], kValues[k]});
    call(rdram, ctx, runtime, g.ld32(setState), {1, 0});

    // PS2RECOMP-QUIRK: cvt.s.w goes through the recompiler's FPU helper.
    const float one = fbits(0x3F800000u);
    const float width = cvtsw(int32_t(g.ld32(fade + 0x1C))), height = cvtsw(int32_t(g.ld32(fade + 0x20)));
    const auto vertex = [&](uint32_t at, float x, float y) {
        g.stf(at, x);
        g.stf(at + 4, y);
        g.stf(at + 8, one);
        for (uint32_t c = 0; c < 4; ++c)
            g.stf(at + 0x20 + 4 * c, cvtsw(int32_t(g.ld8(fade + 0x14 + c))));
    };
    vertex(quad, 0.0f, 0.0f);
    vertex(quad + 0x40, 0.0f, height);
    vertex(quad + 0x80, width, 0.0f);
    vertex(quad + 0xC0, width, height);
    call(rdram, ctx, runtime, g.ld32(draw), {4, quad, 4});

    uint32_t answer = 0;
    for (uint32_t k = 0; k < 7; ++k)
        answer = call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], g.ld32(saved + 4 * k)});
    ret(ctx, answer);
}
