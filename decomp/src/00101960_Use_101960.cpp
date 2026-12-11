// 0x101960 Use_101960(obj, x): func_100698 (0x100698)(obj, x); r = func_1654F8 (0x1654F8)(the object at
// 0x338668, x); when r is set and has +0x660, func_102600 (0x102600)(obj, r)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101960, Use_101960, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x100698u);
    setReg64(ctx, 5, x);
    const uint32_t r = call(rdram, ctx, runtime, 0x1654F8u, {g.ld32(0x338668u)});
    if (r != 0)
    {
        setReg(ctx, 2, g.ld32(r + 0x660));
        if (g.ld32(r + 0x660) != 0)
        {
            setReg64(ctx, 4, obj);
            call(rdram, ctx, runtime, 0x102600u, {static_cast<uint32_t>(obj), r});
        }
    }
    retVoid(ctx);
}
