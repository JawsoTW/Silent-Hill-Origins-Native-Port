// 0x302A48 SkipHeaderFields (r): reads and drops fields of 1, 8, 1, 7, 1, 20, 1, 22, 1 and 22 bits (bit reader 0x300488); returns the last
#include "decomp_d.h"

PS2X_DECOMP(0x302A48, SkipHeaderFields, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t r = arg(ctx, 0);
    for (uint32_t n : {1u, 8u, 1u, 7u, 1u, 20u, 1u, 22u, 1u, 22u})
        jal(rdram, ctx, runtime, 0x300488u, {r, n});
    retVoid(ctx);
}
