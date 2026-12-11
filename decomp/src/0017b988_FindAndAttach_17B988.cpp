// 0x17B988 FindAndAttach_17B988(obj, a, b): r = func_200748 (0x200748)(a, b); when found, func_17B9D8
// (0x17B9D8)(obj, r, 0); returns r
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B988, FindAndAttach_17B988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    const uint32_t r = call(rdram, ctx, runtime, 0x200748u);
    if (r != 0)
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x17B9D8u, {static_cast<uint32_t>(obj), r, 0});
    }
    ret(ctx, r);
}
