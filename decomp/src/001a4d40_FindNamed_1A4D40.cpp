// 0x1A4D40 FindNamed_1A4D40(obj, name): the first of the obj+0x2C 0x44-byte slots at obj+0x30 whose name
// (0x1A4F00(slot)) equals name (0x317258 == 0), or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4D40, FindNamed_1A4D40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (g.ld32(obj + 0x2Cu) != 0)
    {
        uint32_t slot = obj + 0x30u;
        for (uint32_t i = 0;;)
        {
            const uint32_t s = call(rdram, ctx, runtime, 0x1A4F00u, {slot});
            call(rdram, ctx, runtime, 0x317258u, {s, name});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, slot);
                return;
            }
            ++i;
            if (i >= g.ld32(obj + 0x2Cu))
                break;
            slot += 0x44u;
        }
    }
    ret(ctx, 0);
}
