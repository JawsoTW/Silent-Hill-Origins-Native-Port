// 0x17B3D8 PlayCue_17B3D8(obj, state): 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only asked when
// obj->+0x24 is 0); 1 at once when func_204530 (0x204530)(state->+0xC) is set; else plays the cue named by
// sprintf (0x313F10) with the format 0x696EF8 (state->+0x10, state->+0xC) when +0x10 is set, falling back to the
// format 0x696F08 (state->+0xC) when that gave nothing (func_19C668 (0x19C668)(text)); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B3D8, PlayCue_17B3D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t text = frame.at(0);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x204530u, {g.ld32(state + 0xC)});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 1);
    uint64_t played = 0;
    const uint32_t group = g.ld32(state + 0x10);
    setReg(ctx, 6, group);
    setReg(ctx, 5, 0x690000u);
    if (group != 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {text, 0x696EF8u, group, g.ld32(state + 0xC)});
        call(rdram, ctx, runtime, 0x19C668u, {text});
        played = reg64(ctx, 2);
    }
    if (played == 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {text, 0x696F08u, g.ld32(state + 0xC)});
        call(rdram, ctx, runtime, 0x19C668u, {text});
    }
    ret(ctx, 1);
}
