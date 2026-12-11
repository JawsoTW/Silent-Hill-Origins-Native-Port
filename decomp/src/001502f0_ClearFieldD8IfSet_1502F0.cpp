// 0x1502F0 ClearFieldD8IfSet_1502F0(x, obj): ClearFieldD8IfMatch_14F208 (0x14F208)(obj, x) when obj is set,
// returning what that returns; else returns x
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1502F0, ClearFieldD8IfSet_1502F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4), obj = reg64(ctx, 5);
    setReg64(ctx, 2, x);
    setReg64(ctx, 4, obj);
    if (obj != 0)
    {
        setReg64(ctx, 5, x);
        call(rdram, ctx, runtime, 0x14F208u);
    }
    retVoid(ctx);
}
