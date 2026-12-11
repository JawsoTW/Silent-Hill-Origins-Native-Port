// 0x20F380 Shutdown20F380(obj): 0x20ED30(obj, 1), 0x20ED30(obj, 0), 0x20F408(obj, word obj+4, 0x68), obj+4 = 0,
// then 0x20F4B0(obj) (tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F380, Shutdown20F380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    for (int32_t which = 1; which >= 0; --which)
        call(rdram, ctx, runtime, 0x20ED30u, {obj, static_cast<uint32_t>(which)});
    call(rdram, ctx, runtime, 0x20F408u, {obj, ld32(rdram, obj + 4u), 0x68u});
    st32(rdram, obj + 4u, 0);
    call(rdram, ctx, runtime, 0x20F4B0u, {obj});
    retVoid(ctx);
}
