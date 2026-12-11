// 0x17D2D8 CallThenOnPart44_17D2D8(obj, x): func_13BF68 (0x13BF68)(obj, x), then func_107270
// (0x107270)(obj + 0x44, x); returns what the second returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D2D8, CallThenOnPart44_17D2D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x107270u, {obj + 0x44u});
    retVoid(ctx);
}
