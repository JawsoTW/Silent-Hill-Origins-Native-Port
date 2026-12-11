// 0x1AF240 FindReadyItemUp(obj): the first item of obj's list (+0x34, nodes {item, next}) whose +0x20 and +0x10 are
// both set; if none, the same for the object at obj+0x40 (recursively); 0 at the end.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF240, FindReadyItemUp, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t n = g.ld32(obj + 0x34u); n != 0; n = g.ld32(n + 4u))
    {
        const uint32_t item = g.ld32(n);
        if (g.ld32(item + 0x20u) != 0 && g.ld32(item + 0x10u) != 0)
            return ret(ctx, item);
    }
    const uint32_t up = g.ld32(obj + 0x40u);
    if (up == 0)
        return ret(ctx, 0);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1AF240u, {up});
    retVoid(ctx);
}
