// 0x12B8E0 Call126838Unless2BC8(obj): obj->+0x2BC8 set: returns 0x68C9B8; else returns 0x126838(obj + 0x40)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B8E0, Call126838Unless2BC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x2BC8) != 0)
    {
        ret(ctx, 0x68C9B8u);
        return;
    }
    call(rdram, ctx, runtime, 0x126838u, {obj + 0x40});
    retVoid(ctx);
}
