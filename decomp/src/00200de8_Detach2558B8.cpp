// 0x200DE8 Detach2558B8(obj, out): with s = word obj+0x3C: 0x2558B8(s, obj), s+4 = 0, *out = obj; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200DE8, Detach2558B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t owner = ld32(rdram, obj + 0x3Cu);
    call(rdram, ctx, runtime, 0x2558B8u, {owner, obj});
    st32(rdram, owner + 4u, 0);
    st32(rdram, out, obj);
    ret(ctx, 0);
}
