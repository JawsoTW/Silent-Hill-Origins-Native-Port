// 0x1C51A0 Shutdown_1C51A0(obj): 0x1C5220(obj), 0x1C51D8(obj), then 0x17F878(obj+0x2D8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C51A0, Shutdown_1C51A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1C5220u, {obj});
    call(rdram, ctx, runtime, 0x1C51D8u, {obj});
    call(rdram, ctx, runtime, 0x17F878u, {g.ld32(obj + 0x2D8u)});
    retVoid(ctx);
}
