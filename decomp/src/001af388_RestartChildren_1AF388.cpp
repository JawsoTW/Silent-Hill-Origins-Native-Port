// 0x1AF388 RestartChildren_1AF388(obj): for each node of the list at obj+0x34 (+0 item, +4 next): the item's method
// 0xB4 (vtable at +0x258) with 0, method 0x84, and method 0xB4 with 1 again when the item's +0x18 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF388, RestartChildren_1AF388, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        auto self = [&](uint32_t vt, uint32_t off) { return item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off)))); };
        uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xB4u), {self(vt, 0xB0u), 0});
        vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0x84u), {self(vt, 0x80u)});
        const uint32_t active = g.ld32(item + 0x18u);
        setReg(ctx, 2, active);
        setReg(ctx, 5, 1);
        if (active != 0)
        {
            vt = g.ld32(item + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vt + 0xB4u), {self(vt, 0xB0u), 1});
        }
    }
    retVoid(ctx);
}
