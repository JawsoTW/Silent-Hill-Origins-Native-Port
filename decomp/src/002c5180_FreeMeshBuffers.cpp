// 0x2C5180 FreeMeshBuffers (m): frees the buffers +0xC and +0 with the free hook at 0x7310D4 and +0x24 and +0x18 with 0x2B4B40, each
// only when it is not a fixed address (bits 0x70000000 clear); v0 is left as the last call's result or those bits
#include "decomp_d.h"

PS2X_DECOMP(0x2C5180, FreeMeshBuffers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const uint32_t kFixed = 0x70000000u;
    uint32_t p = g.ld32(m + 0xC);
    if ((p & kFixed) == 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {p});
    p = g.ld32(m + 0x24);
    if ((p & kFixed) == 0)
        jal(rdram, ctx, runtime, 0x2B4B40u, {p});
    p = g.ld32(m);
    if ((p & kFixed) == 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {p});
    p = g.ld32(m + 0x18);
    if ((p & kFixed) == 0)
    {
        jal(rdram, ctx, runtime, 0x2B4B40u, {p});
        retVoid(ctx);
        return;
    }
    ret(ctx, p & kFixed);
}
