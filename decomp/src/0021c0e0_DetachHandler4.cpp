// 0x21C0E0 DetachHandler4(obj): when obj+4 is set, calls the function at (word obj+4)+0x28 with obj; then obj+0x14
// = 0 and obj+4 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C0E0, DetachHandler4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t handler = ld32(rdram, obj + 4u);
    if (handler != 0)
    {
        const uint32_t fn = ld32(rdram, handler + 0x28u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj});
    }
    else
        setReg(ctx, 2, 0);
    st32(rdram, obj + 0x14u, 0);
    st32(rdram, obj + 4u, 0);
    retVoid(ctx);
}
