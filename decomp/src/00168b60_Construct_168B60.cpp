// 0x168B60 Construct_168B60(obj, x): vtable +4 = 0x694110, func_1FEC30 (0x1FEC30)(obj, 0x6F8878), then returns
// func_1FF188 (0x1FF188)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168B60, Construct_168B60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x694110u);
    call(rdram, ctx, runtime, 0x1FEC30u, {static_cast<uint32_t>(obj), 0x6F8878u});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
