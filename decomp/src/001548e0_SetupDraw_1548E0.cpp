// 0x1548E0 SetupDraw_1548E0(obj, view): sets nine render states through the function at 0x730FD8+0x10
// ((9,2) (2,3) (14,0) (6,0) (8,0) (12,1) (7,2) (10,5) (11,6), the pointer read again before each call), then with
// scale = 1.0 / view+0x80 calls func_155960(obj+0xA4's word, obj+0x74, obj+0x4C, obj+0x88, obj+0x9C's word,
// FindCurrentInList48 (0x155240)(obj), obj+0x48's word, obj+0x44's word; stack: the byte obj+0xEF and the words
// obj+0x100 / +0x104 / +0x108; f12 = scale), func_154A30(obj, scale) and func_154C38(obj, scale).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1548E0, SetupDraw_1548E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kRenderStates = 0x730FD8u;
    constexpr uint32_t kStates[9][2] = {{9, 2}, {2, 3}, {14, 0}, {6, 0}, {8, 0}, {12, 1}, {7, 2}, {10, 5}, {11, 6}};
    for (const auto &state : kStates)
        call(rdram, ctx, runtime, g.ld32(kRenderStates + 0x10), {state[0], state[1]});
    ctx->f[0] = g.ldf(view + 0x80);
    const float scale = div_s(1.0f, ctx->f[0]);
    const uint32_t current = call(rdram, ctx, runtime, 0x155240u, {obj});
    const uint32_t flag = g.ld8(obj + 0xEF);
    const uint32_t w100 = g.ld32(obj + 0x100), w104 = g.ld32(obj + 0x104), w108 = g.ld32(obj + 0x108);
    setReg(ctx, 8, g.ld32(obj + 0x9C));
    setReg(ctx, 9, current);
    setReg(ctx, 10, g.ld32(obj + 0x48));
    setReg(ctx, 11, g.ld32(obj + 0x44));
    g.st32(frame.at(0), flag);
    g.st32(frame.at(8), w100);
    g.st32(frame.at(0x10), w104);
    g.st32(frame.at(0x18), w108);
    ctx->f[12] = scale;
    call(rdram, ctx, runtime, 0x155960u, {g.ld32(obj + 0xA4), obj + 0x74, obj + 0x4C, obj + 0x88});
    ctx->f[12] = scale;
    call(rdram, ctx, runtime, 0x154A30u, {obj});
    ctx->f[12] = scale;
    call(rdram, ctx, runtime, 0x154C38u, {obj});
    retVoid(ctx);
}
