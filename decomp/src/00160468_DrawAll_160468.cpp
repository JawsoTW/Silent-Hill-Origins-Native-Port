// 0x160468 DrawAll_160468(a, b, c, d): with objects in the list 0x338644 (linked by +0x44), saves render states 10 /
// 11 (the getter 0x730FD8+0x14), sets states (8,0) (6,1) (12,1) (10,2) (11,6) (the setter +0x10), calls
// SetWord6B3564 (0x2315D8)(0), and for each object with +0x50 set sets state 1 to its +0x4C and calls func_15FA68
// (0x15FA68)(obj, a, b, c, d); then SetWord6B3564(1), restores states 10 / 11 and sets (8,1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x160468, DrawAll_160468, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    const Frame frame(ctx, 0x90);
    constexpr uint32_t kList = 0x338644u, kRender = 0x730FD8u;
    if (g.ld32(kList) == 0)
        return ret(ctx, 0u);
    const uint32_t saved = frame.at(0);
    call(rdram, ctx, runtime, g.ld32(kRender + 0x14), {0xA, saved});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x14), {0xB, saved + 4});
    constexpr uint32_t kStates[5][2] = {{8, 0}, {6, 1}, {12, 1}, {10, 2}, {11, 6}};
    for (const auto &state : kStates)
        call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {state[0], state[1]});
    call(rdram, ctx, runtime, 0x2315D8u, {0});
    for (uint32_t obj = g.ld32(kList); obj != 0; obj = g.ld32(obj + 0x44))
    {
        if (g.ld32(obj + 0x50) == 0)
            continue;
        call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {1, g.ld32(obj + 0x4C)});
        setReg(ctx, 4, obj);
        setReg64(ctx, 5, a);
        setReg64(ctx, 6, b);
        setReg64(ctx, 7, c);
        setReg64(ctx, 8, d);
        call(rdram, ctx, runtime, 0x15FA68u);
    }
    call(rdram, ctx, runtime, 0x2315D8u, {1});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {0xA, g.ld32(saved)});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {0xB, g.ld32(saved + 4)});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {8, 1});
    retVoid(ctx);
}
