// 0x2DAAC8 ForEachChannel (obj, kind): n = the halfword +0xC (kind 1) or +0xE (else) of obj->+0->+0x4C; 0x2DA440(obj, i, kind) for
// i = 0 .. n-1 (v0 = obj->+0 when n is 0)
#include "decomp_d.h"

PS2X_DECOMP(0x2DAAC8, ForEachChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), kind = arg(ctx, 1);
    const uint32_t first = g.ld32(obj);
    const uint32_t n = g.ld16(g.ld32(first + 0x4C) + (reg64(ctx, 5) == 1 ? 0xC : 0xE));
    if (n == 0)
    {
        ret(ctx, first);
        return;
    }
    for (uint32_t i = 0; i < n; ++i)
        jal(rdram, ctx, runtime, 0x2DA440u, {obj, i, kind});
    retVoid(ctx);
}
