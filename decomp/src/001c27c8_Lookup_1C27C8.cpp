// 0x1C27C8 Lookup_1C27C8(a0, key): 0 for no key; otherwise r = 0x1F3648(0x1902E0(*0x338B2C)+0x4C, 0), then
// 0x190318(*0x338B2C, key), and returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C27C8, Lookup_1C27C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t owner = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu)});
    const uint32_t r = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(owner + 0x4Cu), 0});
    call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), key});
    ret(ctx, r);
}
