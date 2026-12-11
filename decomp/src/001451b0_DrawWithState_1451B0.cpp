// 0x1451B0 DrawWithState_1451B0(): the render states 8, 6, 0x14, 0xA and 0xB are saved (*(0x730FD8 + 0x14)(state,
// &slot)) and set for the draw (*(0x730FD8 + 0x10): 8 = 0, 6 = 1, 7 = 2, 9 = 2, 0xC = 1, 0x14 = 2, 0xA = 2, 0xB = 2,
// 1 = 0,
// 0x14 = 2); func_247F70 (0x247F70)(0xFFFFFF); the *0x3384C0 records 0x6B55C8 are drawn (func_247FA8
// (0x247FA8)(0x6B55C8,
// n, 0, 0x18), then, when that says yes, func_2480A8 (0x2480A8)(3, 0x6BE268, *0x3384C4) and func_248058 (0x248058));
// their
// +0xC words (0x24 apart) are cleared, state 0x14 = 3 and they are drawn again; the saved states are put back;
// returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1451B0, DrawWithState_1451B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t saved = frame.at(0);
    const uint32_t table = 0x730FD8u, records = 0x6B55C8u;
    auto get = [&](uint32_t state, uint32_t slot)
    {
        const uint32_t hook = g.ld32(table + 0x14);
        setReg(ctx, 2, hook);
        call(rdram, ctx, runtime, hook, {state, slot});
    };
    auto set = [&](uint32_t state, uint32_t value)
    {
        const uint32_t hook = g.ld32(table + 0x10);
        setReg(ctx, 2, hook);
        call(rdram, ctx, runtime, hook, {state, value});
    };
    auto draw = [&]()
    {
        if (call(rdram, ctx, runtime, 0x247FA8u, {records, g.ld32(0x3384C0u), 0, 0x18}) != 0)
        {
            call(rdram, ctx, runtime, 0x2480A8u, {3, 0x6BE268u, g.ld32(0x3384C4u)});
            call(rdram, ctx, runtime, 0x248058u);
        }
    };
    get(8, saved);
    get(6, saved + 4);
    get(0x14, saved + 8);
    get(0xA, saved + 0xC);
    get(0xB, saved + 0x10);
    set(8, 0);
    set(6, 1);
    set(7, 2);
    set(9, 2);
    set(0xC, 1);
    set(0x14, 2);
    set(0xA, 2);
    set(0xB, 2);
    set(1, 0);
    set(0x14, 2);
    call(rdram, ctx, runtime, 0x247F70u, {0xFFFFFFu});
    draw();
    const int32_t n = static_cast<int32_t>(g.ld32(0x3384C0u));
    for (int32_t i = 0; i < n; ++i)
        for (uint32_t b = 0; b < 4; ++b)
            g.st8(records + 0xC + 0x24 * i + b, 0);
    set(0x14, 3);
    draw();
    set(8, g.ld32(saved));
    set(6, g.ld32(saved + 4));
    set(0x14, g.ld32(saved + 8));
    set(0xA, g.ld32(saved + 0xC));
    set(0xB, g.ld32(saved + 0x10));
    ret(ctx, 0);
}
