// 0x150318 ForEachChild180(obj, x): for each e in the list obj->+0x10 (next at +0x180): 0x14F248(e, x);
// v0 is the last call's (as it came with no entries)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150318, ForEachChild180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    for (uint32_t e = g.ld32(obj + 0x10); e != 0; e = g.ld32(e + 0x180))
        call(rdram, ctx, runtime, 0x14F248u, {e, x});
    retVoid(ctx);
}
