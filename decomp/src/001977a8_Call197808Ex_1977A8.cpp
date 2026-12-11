// 0x1977A8 Call197808Ex_1977A8(obj, value, value2, value3): obj->+0x9E0 = value3, then obj->+0x9E4 = value2, then
// *obj = value, then 0x197808(a0 as it came), then returns obj (64-bit)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1977A8, Call197808Ex_1977A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2), value3 = arg(ctx, 3);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj + 0x9E0, value3);
    g.st32(obj + 0x9E4, value2);
    g.st32(obj, value);
    call(rdram, ctx, runtime, 0x197808u);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
