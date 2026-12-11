// 0x317258 strcasecmp (a, b): newlib's strcasecmp: tolower (0x31E6E8) of the signed chars until they differ or a ends; the
// result is tolower of the two unsigned bytes where it stopped, subtracted
#include "decomp_d.h"

PS2X_DECOMP(0x317258, strcasecmp, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    auto sb = [&](uint32_t p) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p)))); };
    for (;;)
    {
        const uint32_t c = sb(a);
        if (c == 0)
            break;
        jal(rdram, ctx, runtime, 0x31E6E8u, {c});
        const uint64_t la = reg64(ctx, 2);
        jal(rdram, ctx, runtime, 0x31E6E8u, {sb(b)});
        if (la != reg64(ctx, 2))
            break;
        ++a;
        ++b;
    }
    const uint32_t ra = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(a)});
    const uint32_t rb = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(b)});
    ret(ctx, ra - rb);
}
