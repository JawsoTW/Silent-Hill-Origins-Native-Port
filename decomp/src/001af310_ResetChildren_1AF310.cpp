// 0x1AF310 ResetChildren_1AF310(obj): for each node of the list at obj+0x34 (+0 item, +4 next): the item's method
// 0xB4 (vtable at +0x258) with 0, then method 0x2C with 0 when the item's +0x18 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF310, ResetChildren_1AF310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xB4u),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xB0u)))), 0});
        setReg(ctx, 5, 0);
        setReg(ctx, 2, g.ld32(item + 0x18u));
        if (g.ld32(item + 0x18u) != 0)
        {
            vt = g.ld32(item + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x2Cu),
                 {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u)))), 0});
        }
    }
    retVoid(ctx);
}
