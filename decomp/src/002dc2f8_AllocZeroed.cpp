// 0x2DC2F8 AllocZeroed (count, size): p = Malloc (0x3151C8) of count * size bytes; when it worked, 0x3124F4(p, 0, that size)
// (memset); returns p
#include "decomp_d.h"

PS2X_DECOMP(0x2DC2F8, AllocZeroed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t bytes = arg(ctx, 0) * arg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x3151C8u, {bytes});
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x3124F4u, {p, 0u, bytes});
    ret(ctx, p);
}
