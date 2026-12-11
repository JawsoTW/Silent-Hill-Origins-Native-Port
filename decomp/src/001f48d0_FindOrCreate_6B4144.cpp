// 0x1F48D0 FindOrCreate_6B4144(): r = 0x1F4E98(word 0x6B4144, word 0x33EB00, 1); when r is 0,
// 0x1F4B88(word 0x6B4144, word 0x33EB00) instead (tail). Returns r / that result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F48D0, FindOrCreate_6B4144, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t found = call(rdram, ctx, runtime, 0x1F4E98u, {ld32(rdram, 0x6B4144u), ld32(rdram, 0x33EB00u), 1u});
    if (found != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1F4B88u, {ld32(rdram, 0x6B4144u), ld32(rdram, 0x33EB00u)});
    retVoid(ctx);
}
