// 0x1C85C0 UpdateByState274(obj): when obj+0x270 is set, runs the handler for the state at obj+0x274: 1 ->
// 0x1C7EE8(obj), 2 -> 0x1C8638(obj), 3 -> 0x1C8698(obj). Otherwise returns 1 (3 for states above 3), as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C85C0, UpdateByState274, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x270u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x274u));
    uint32_t handler = 0;
    if (state == 1)
        handler = 0x1C7EE8u;
    else if (state == 2)
        handler = 0x1C8638u;
    else if (state == 3)
        handler = 0x1C8698u;
    if (handler == 0)
    {
        ret(ctx, state < 2 ? 1u : 3u);
        return;
    }
    call(rdram, ctx, runtime, handler);
    retVoid(ctx);
}
