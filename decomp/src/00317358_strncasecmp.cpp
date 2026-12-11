// 0x317358 strncasecmp (a, b, n): newlib's strncasecmp with tolower (0x31E6E8) on the signed chars while comparing; the final
// difference is tolower of the two unsigned bytes where it stopped
#include "decomp_d.h"

PS2X_DECOMP(0x317358, strncasecmp, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t n = arg(ctx, 2);
    auto sb = [&](uint32_t p) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p)))); };
    for (bool first = true;; first = false)
    {
        if (!first)
            ++b;
        if (--n == 0xFFFFFFFFu)
            break;
        const uint32_t ca = jal(rdram, ctx, runtime, 0x31E6E8u, {sb(a)});
        const uint32_t cb = jal(rdram, ctx, runtime, 0x31E6E8u, {sb(b)});
        if (ca != cb || n == 0 || g.ld8(a) == 0 || g.ld8(b) == 0)
            break;
        ++a;
    }
    const uint32_t ra = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(a)});
    const uint32_t rb = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(b)});
    ret(ctx, ra - rb);
}
