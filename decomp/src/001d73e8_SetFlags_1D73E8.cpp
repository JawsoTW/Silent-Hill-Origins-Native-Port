// 0x1D73E8 SetFlags_1D73E8(on, id): only for id 0xFFFF; turns the eleven global switches 0x6F8860..0x6F88B0 (8
// bytes apart) on with 0x1FEF98(switch), or off in the reverse order with 0x1FEFB0(switch, 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D73E8, SetFlags_1D73E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t on = reg64(ctx, 4);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (on != 0)
    {
        for (uint32_t sw = 0x6F8860u; sw <= 0x6F88B0u; sw += 8u)
            call(rdram, ctx, runtime, 0x1FEF98u, {sw});
    }
    else
    {
        for (uint32_t sw = 0x6F88B0u; sw >= 0x6F8860u; sw -= 8u)
            call(rdram, ctx, runtime, 0x1FEFB0u, {sw, 2});
    }
    retVoid(ctx);
}
