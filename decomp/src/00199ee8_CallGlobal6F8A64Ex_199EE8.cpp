// 0x199EE8 CallGlobal6F8A64Ex_199EE8(value): res = Global6F8A64 (0x1D9908)(), then res->+0x6A4 = g.ld32(0x338BD0 +
// (value << 2)); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199EE8, CallGlobal6F8A64Ex_199EE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    const uint32_t res = call(rdram, ctx, runtime, 0x1D9908u);
    g.st32(res + 0x6A4, g.ld32(0x338BD0u + (value << 2)));
    retVoid(ctx);
}
