// 0x20B140 NotifyAndCount1A4(obj): when obj+0x54 is set, calls the function at (word obj+0x1CC)+8 (obj passed on);
// then the count at (word obj+0x1A4)+0xC goes up by 1 (the new count is returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B140, NotifyAndCount1A4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t counter = ld32(rdram, obj + 0x1A4u);
    if (ld32(rdram, obj + 0x54u) != 0)
    {
        const uint32_t handlers = ld32(rdram, obj + 0x1CCu);
        const uint32_t fn = ld32(rdram, handlers + 8u);
        setReg(ctx, 3, handlers);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
    }
    const uint32_t count = ld32(rdram, counter + 0xCu) + 1u;
    st32(rdram, counter + 0xCu, count);
    ret(ctx, count);
}
