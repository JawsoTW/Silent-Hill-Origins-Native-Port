// 0x1A4938 AddOrUpdate_1A4938(obj, rec): e = 0x1A4D40(obj, rec+0x44); when nothing is found, e = the next of the
// 0x44-byte slots at obj+0x30 (count at obj+0x2C); then 0x1A4DE8(e, rec).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4938, AddOrUpdate_1A4938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), rec = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1A4D40u, {obj, g.ld32(rec + 0x44u)});
    uint32_t e = reg(ctx, 2);
    if (reg64(ctx, 2) == 0)
    {
        const uint32_t n = g.ld32(obj + 0x2Cu);
        g.st32(obj + 0x2Cu, n + 1u);
        e = obj + n * 0x44u + 0x30u;
    }
    call(rdram, ctx, runtime, 0x1A4DE8u, {e, rec});
    retVoid(ctx);
}
