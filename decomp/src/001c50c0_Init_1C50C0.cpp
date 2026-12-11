// 0x1C50C0 Init_1C50C0(obj): runs 0x1B5D10(obj), stores 0x1B25F0(+0x44's, +0x2D4's) at +0x2D0 and 0x17F698() at
// +0x2D8, then runs 0x1C51D8(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C50C0, Init_1C50C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5D10u, {});
    g.st32(obj + 0x2D0u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x2D4u)}));
    g.st32(obj + 0x2D8u, call(rdram, ctx, runtime, 0x17F698u, {}));
    call(rdram, ctx, runtime, 0x1C51D8u, {obj});
    retVoid(ctx);
}
