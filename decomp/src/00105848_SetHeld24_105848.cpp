// 0x105848 SetHeld24_105848(obj, x): when obj->+0x24 is set, func_105900 (0x105900)(obj, it); obj->+0x24 = x;
// when x is set, func_1045D0 (0x1045D0)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105848, SetHeld24_105848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    if (g.ld32(o + 0x24) != 0)
        call(rdram, ctx, runtime, 0x105900u, {o, g.ld32(o + 0x24)});
    g.st32(o + 0x24, static_cast<uint32_t>(x));
    if (x != 0)
    {
        setReg64(ctx, 4, obj);
        setReg64(ctx, 5, x);
        call(rdram, ctx, runtime, 0x1045D0u);
    }
    retVoid(ctx);
}
