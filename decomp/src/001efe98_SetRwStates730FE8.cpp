// 0x1EFE98 SetRwStates730FE8(): through the function in the word at 0x730FE8 (RwEngineInstance render-state setter,
// read again before each call): (10, 5), (11, 6), (21, 0), (6, 0), (8, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EFE98, SetRwStates730FE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t states[5][2] = {{10, 5}, {11, 6}, {21, 0}, {6, 0}, {8, 0}};
    for (const auto &s : states)
    {
        const uint32_t fn = g.ld32(0x730FE8u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {s[0], s[1]});
    }
    retVoid(ctx);
}
