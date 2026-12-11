// 0x2064D8 StaticDestroy_2055D0(): runs the file's static destructors: 0x2055D0(0, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2064D8, StaticDestroy_2055D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2055D0u, {0u, 0xFFFFu});
    retVoid(ctx);
}
