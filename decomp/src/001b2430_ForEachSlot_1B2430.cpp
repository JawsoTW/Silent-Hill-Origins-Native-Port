// 0x1B2430 ForEachSlot_1B2430(obj, keep): 0x17EA18(obj, 0) unless keep; then method 0x84 (vtable at +0x258) of each
// of the 29 items at obj+0x15C that is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2430, ForEachSlot_1B2430, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) == 0)
        call(rdram, ctx, runtime, 0x17EA18u, {obj, arg(ctx, 1)});
    for (uint32_t i = 0; i < 29; ++i)
    {
        const uint32_t item = g.ld32(obj + 0x15Cu + i * 4u);
        if (item == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x80u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x84u), {self, item});
    }
    retVoid(ctx);
}
