// 0x1C4828 Stop_1C4828(obj): runs 0x1AEF80(obj) and, with a name at +0x260, +0x264 = 0x1F3648(name, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4828, Stop_1C4828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    if (g.ld32(obj + 0x260u) != 0)
        g.st32(obj + 0x264u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x260u), 0u}));
    retVoid(ctx);
}
