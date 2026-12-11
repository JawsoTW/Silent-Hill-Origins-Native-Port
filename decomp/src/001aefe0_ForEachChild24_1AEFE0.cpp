// 0x1AEFE0 ForEachChild24_1AEFE0(obj, x): for each node of the list at obj+0x34 (+0 item, +4 next) with an item, the
// item's method 0x24 (vtable at +0x258) with x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AEFE0, ForEachChild24_1AEFE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 1);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        setReg(ctx, 5, x);
        setReg(ctx, 6, item);
        if (item == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x20u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x24u), {self, x, item});
    }
    retVoid(ctx);
}
