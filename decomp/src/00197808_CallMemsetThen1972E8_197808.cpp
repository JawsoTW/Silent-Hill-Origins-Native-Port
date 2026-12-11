// 0x197808 CallMemsetThen1972E8_197808(obj): obj->+4 = *obj, then obj->+0x9D0 = *obj, then memset (0x3124F4)(obj +
// 0x9EC, 0, 0x400), then obj->+0x9E8 = 0, then obj->+0xDEC = 0, then 0x1972E8(obj); returns what the last call
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x197808, CallMemsetThen1972E8_197808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint32_t t1 = g.ld32(obj);
    g.st32(obj + 4, t1);
    g.st32(obj + 0x9D0, t1);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x9EC, 0, 0x400u});
    g.st32(obj + 0x9E8, 0);
    g.st32(obj + 0xDEC, 0);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x1972E8u);
    retVoid(ctx);
}
