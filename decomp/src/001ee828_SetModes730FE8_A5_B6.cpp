// 0x1EE828 SetModes730FE8_A5_B6(): through the function at 0x730FE8 (read again for each call): f(0xA, 5), f(0xB, 6).
// Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EE828, SetModes730FE8_A5_B6, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xAu, 5u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xBu, 6u});
    ret(ctx, 0);
}
