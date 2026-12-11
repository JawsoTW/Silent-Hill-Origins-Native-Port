// 0x2543B8 WriteBounds2543B8(stream, unused, obj): writes the two 4-byte words at +0x2C and +0x30 of the object at obj+0x6C
// with 0x249E08(stream, word, 4); returns stream when both worked, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2543B8, WriteBounds2543B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x6Cu) + 0x2Cu, 4});
    const bool first = reg64(ctx, 2) != 0;
    setReg(ctx, 4, stream);
    if (!first)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(obj + 0x6Cu) + 0x30u, 4});
    return ret(ctx, reg64(ctx, 2) != 0 ? stream : 0u);
}
