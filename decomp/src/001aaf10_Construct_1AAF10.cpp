// 0x1AAF10 Construct_1AAF10(obj, arg): vtables 0x69B648 at +0 and 0x69B490 at +0x120, 0x1AC038(obj + 0x170, 2),
// then 0x1AB768(obj, arg).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAF10, Construct_1AAF10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1);
    g.st32(obj, 0x69B648u);
    call(rdram, ctx, runtime, 0x1AC038u, {obj + 0x170u, 2});
    g.st32(obj + 0x120u, 0x69B490u);
    call(rdram, ctx, runtime, 0x1AB768u, {obj, a});
    retVoid(ctx);
}
