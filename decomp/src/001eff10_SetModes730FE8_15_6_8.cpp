// 0x1EFF10 SetModes730FE8_15_6_8(): through the function at 0x730FE8 (read again for each call): f(0x15, 1), f(6, 1),
// f(8, 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EFF10, SetModes730FE8_15_6_8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0x15u, 1u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {6u, 1u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {8u, 1u});
    retVoid(ctx);
}
