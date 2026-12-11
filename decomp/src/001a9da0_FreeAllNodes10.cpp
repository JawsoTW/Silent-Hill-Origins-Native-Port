// 0x1A9DA0 FreeAllNodes10(obj): every node of the list at obj+0x10 (next at +8, read before freeing) is given back
// with 0x1A54A0(pool = word at obj+8, node); then obj+0xC, +0x14, +0x10 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9DA0, FreeAllNodes10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t n = g.ld32(obj + 0x10u);
    while (n != 0)
    {
        const uint32_t pool = g.ld32(obj + 8u);
        const uint32_t next = g.ld32(n + 8u);
        call(rdram, ctx, runtime, 0x1A54A0u, {pool, n});
        n = next;
    }
    g.st32(obj + 0xCu, 0);
    g.st32(obj + 0x14u, 0);
    g.st32(obj + 0x10u, 0);
    retVoid(ctx);
}
