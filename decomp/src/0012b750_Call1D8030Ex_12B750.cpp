// 0x12B750 Call1D8030Ex_12B750(obj): res = 0x1D8030(), then obj->+0x28F0 = res->+0x14, then returns obj + 0x28CC
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B750, Call1D8030Ex_12B750, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t res = call(rdram, ctx, runtime, 0x1D8030u);
    g.st32(obj + 0x28F0, g.ld32(res + 0x14));
    ret(ctx, obj + 0x28CC);
}
