// 0x17B050 ForEachNodeB4Float(obj, f12): for each e in the list obj->+0xC (next at +0xB4, read before the
// call): 0x178B90(e, f12); v0 is the last call's (as it came with no entries)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B050, ForEachNodeB4Float, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0);
    uint32_t e = g.ld32(obj + 0xC);
    while (e != 0)
    {
        const uint32_t next = g.ld32(e + 0xB4);
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x178B90u, {e});
        e = next;
    }
    retVoid(ctx);
}
