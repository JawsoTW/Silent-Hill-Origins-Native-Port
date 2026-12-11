// 0x125768 TryPartThenSelf_125768(obj, x): func_1064A0 (0x1064A0)(obj + 0xF84, x); when that returns 0,
// func_101960 (0x101960)(obj, x); returns what the last call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125768, TryPartThenSelf_125768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1064A0u, {static_cast<uint32_t>(obj) + 0xF84u});
    if (reg64(ctx, 2) == 0)
    {
        setReg64(ctx, 4, obj);
        setReg64(ctx, 5, x);
        call(rdram, ctx, runtime, 0x101960u);
    }
    retVoid(ctx);
}
