// 0x126248 ClearFields_126248(obj): obj->+0xEA8 = 0, then memset (0x3124F4)(obj + 0xE88, 0, 32); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126248, ClearFields_126248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xEA8, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xE88, 0, 32u});
    retVoid(ctx);
}
