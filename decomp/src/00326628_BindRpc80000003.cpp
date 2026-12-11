// 0x326628 BindRpc80000003 (): binds the RPC client at 0x72D2C0 to server 0x80000003 with 0x3249D8 (sceSifBindRpc), waiting (a 1M-turn
// busy loop) and asking again until the client's server field +0x24 is set; then clears 0x6875F4 and returns 0 (-1 when
// the bind fails)
#include "decomp_d.h"

PS2X_DECOMP(0x326628, BindRpc80000003, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t client = 0x72D2C0u;
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {client, 0x80000003u, 0});
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(client + 0x24) != 0)
            break;
        for (volatile uint32_t n = 0xFFFFF; n != 0xFFFFFFFFu; n = n - 1) // the game's delay loop
        {
        }
    }
    g.st32(0x6875F4u, 0);
    ret(ctx, 0);
}
