// 0x1D9810 Call2E1E70OnSlots6F8A68(): for each of the 64 pairs {value, used} of the table at 0x6F8A68,
// 0x2E1E70(value, 0). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9810, Call2E1E70OnSlots6F8A68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 64; ++i)
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(0x6F8A68u + i * 8u), 0u});
    ret(ctx, 0); // v0 = the loop test (i < 64), 0 at the end
}
