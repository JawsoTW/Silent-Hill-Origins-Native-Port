// 0x17BAA8 Call25E7F8OnItem(obj, x, item): item = obj->+8 when item is 0 (all 64 bits); then
// 0x25E7F8(item->+0x58, x, item); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BAA8, Call25E7F8OnItem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 6) == 0)
        setReg(ctx, 6, g.ld32(obj + 8));
    const uint32_t item = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(item + 0x58)}); // x (a1) as it came
    retVoid(ctx);
}
