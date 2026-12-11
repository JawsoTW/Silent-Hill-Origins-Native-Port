// 0x17F840 CallGlobal33861CThenSetGlobal338614_17F840(value): *0x33899C = value, then res1 = Global33861C_1586D8
// (0x1586D8)(), then SetGlobal338614_158818 (0x158818)(res1, *0x33899C); returns what the last call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F840, CallGlobal33861CThenSetGlobal338614_17F840, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33899Cu, value);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x1586D8u);
    call(rdram, ctx, runtime, 0x158818u, {res1, g.ld32(0x33899Cu)});
    retVoid(ctx);
}
