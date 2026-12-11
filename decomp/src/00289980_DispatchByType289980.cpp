// 0x289980 DispatchByType289980(object): calls the type's handler (an if-chain on the type at +0): type 1 -> 0x28AF48,
// 2 -> 0x28CE18, 3 -> 0x289AF0, 4 -> 0x290A10, each called with the object and the object returned; other types
// return 0 without a call.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289980, DispatchByType289980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    uint32_t handler = 0;
    switch (static_cast<int32_t>(g.ld32(object)))
    {
    case 1: handler = 0x28AF48u; break;
    case 2: handler = 0x28CE18u; break;
    case 3: handler = 0x289AF0u; break;
    case 4: handler = 0x290A10u; break;
    default: return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, handler, {object});
    return ret(ctx, object);
}
