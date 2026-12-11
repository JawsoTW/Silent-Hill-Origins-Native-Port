// 0x194D28 ClearBlock_194D28(value): memset (0x3124F4)(value + 0x3C, 0, 8), then memset (0x3124F4)(value + 0x44, 0,
// 8), then memset (0x3124F4)(value + 0x50, 0, 64); returns what the last call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194D28, ClearBlock_194D28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {value + 0x3C, 0, 8});
    call(rdram, ctx, runtime, 0x3124F4u, {value + 0x44, 0, 8});
    call(rdram, ctx, runtime, 0x3124F4u, {value + 0x50, 0, 64u});
    retVoid(ctx);
}
