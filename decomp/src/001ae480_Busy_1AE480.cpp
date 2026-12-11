// 0x1AE480 Busy_1AE480(): 1 when 0x1D21D0() says so, otherwise whether *0x6F8610 is set (1 or 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE480, Busy_1AE480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = g.ld32(0x6F8610u) != 0 ? 1u : 0u;
    call(rdram, ctx, runtime, 0x1D21D0u, {});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : flag);
}
