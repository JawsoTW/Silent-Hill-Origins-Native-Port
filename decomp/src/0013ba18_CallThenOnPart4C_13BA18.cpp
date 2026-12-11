// 0x13BA18 CallThenOnPart4C_13BA18(obj, x): func_13C2F0 (0x13C2F0)(obj, x), then func_107B18
// (0x107B18)(obj + 0x4C, x); returns what the second returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BA18, CallThenOnPart4C_13BA18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x13C2F0u);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x107B18u, {obj + 0x4Cu});
    retVoid(ctx);
}
