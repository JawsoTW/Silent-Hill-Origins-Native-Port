// 0x31F618 Reent3_321A10 (reent, x0, x1, x2): newlib reentrant wrapper: errno (0x7292B8) = 0, r = 0x321A10(...);
// r == -1 (64-bit) with errno set: reent->_errno = errno. Returns r
#include "decomp_d.h"

PS2X_DECOMP(0x31F618, Reent3_321A10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    const uint32_t x0 = arg(ctx, 1), x1 = arg(ctx, 2), x2 = arg(ctx, 3);
    g.st32(0x7292B8u, 0);
    jal(rdram, ctx, runtime, 0x321A10u, {x0, x1, x2});
    if (reg64(ctx, 2) == 0xFFFFFFFFFFFFFFFFull)
        if (const uint32_t e = g.ld32(0x7292B8u))
            g.st32(reent, e);
    retVoid(ctx); // v0: r
}
