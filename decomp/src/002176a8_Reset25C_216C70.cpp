// 0x2176A8 Reset25C_216C70(obj): returns 1 if obj+0x54 is 0; else obj+0x260 = 1, u8 +0x25C, +0x264, +0x268, +0x26C =
// 0 and returns 0x216C70(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2176A8, Reset25C_216C70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x54u) == 0)
        return ret(ctx, 1);
    g.st32(obj + 0x260u, 1);
    g.st8(obj + 0x25Cu, 0);
    g.st32(obj + 0x264u, 0);
    g.st32(obj + 0x268u, 0);
    g.st32(obj + 0x26Cu, 0);
    call(rdram, ctx, runtime, 0x216C70u);
    retVoid(ctx);
}
