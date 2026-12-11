// 0x1A2698 Reset1334_1AAF90(obj): obj+0x1334 = 0, then 0x1AAF90(obj + 0x10, obj + 0x1230).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A2698, Reset1334_1AAF90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1334u, 0);
    call(rdram, ctx, runtime, 0x1AAF90u, {obj + 0x10u, obj + 0x1230u});
    retVoid(ctx);
}
