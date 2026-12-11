// 0x1FE238 FreeTreeTo338298(ctxArg, node): for node and its siblings (next at +8): first the same for the children
// (+0xC, recursively), then the node is pushed on the free list at 0x338298 (node+0 = old head).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE238, FreeTreeTo338298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    uint32_t n = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
        return retVoid(ctx);
    do
    {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, 0x1FE238u, {static_cast<uint32_t>(a0), g.ld32(n + 0xCu)});
        const uint32_t head = g.ld32(0x338298u);
        const uint32_t next = g.ld32(n + 8u);
        g.st32(n, head);
        g.st32(0x338298u, n);
        setReg(ctx, 2, head);
        n = next;
    } while (n != 0);
    retVoid(ctx);
}
