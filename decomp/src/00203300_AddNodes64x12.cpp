// 0x203300 AddNodes64x12(obj): p = 0x21BE38(obj + 0x120, 0x300); if it is non-null its 64 nodes of 12 bytes are
// pushed on the free list at obj+0xC (node+8 = 0, node+0 = old head). Returns the last old head read (or p's 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203300, AddNodes64x12, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x21BE38u, {obj + 0x120u, 0x300u});
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    uint32_t n = reg(ctx, 2);
    uint32_t head = 0;
    for (int k = 0; k < 64; ++k, n += 12u)
    {
        g.st32(n + 8u, 0);
        head = g.ld32(obj + 0xCu);
        g.st32(n, head);
        g.st32(obj + 0xCu, n);
    }
    ret(ctx, head);
}
