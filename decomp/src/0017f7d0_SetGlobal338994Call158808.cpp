// 0x17F7D0 SetGlobal338994Call158808(value): the word at 0x338994 = value; r = 0x1586D8(value); returns
// 0x158808(r, f12 = 5.0 when the word at 0x338994 is set, else 1.0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F7D0, SetGlobal338994Call158808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338994u, value);
    const uint32_t r = call(rdram, ctx, runtime, 0x1586D8u); // value (a0) as it came
    ctx->f[12] = g.ld32(0x338994u) != 0 ? 5.0f : 1.0f;
    call(rdram, ctx, runtime, 0x158808u, {r});
    retVoid(ctx);
}
