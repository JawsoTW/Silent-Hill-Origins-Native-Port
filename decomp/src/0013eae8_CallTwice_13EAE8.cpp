// 0x13EAE8 CallTwice_13EAE8(obj): func_13EBE0 (0x13EBE0)(obj), then func_107380 (0x107380)(obj + 0x4C);
// returns what the second returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13EAE8, CallTwice_13EAE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13EBE0u);
    call(rdram, ctx, runtime, 0x107380u, {obj + 0x4C});
    retVoid(ctx);
}
