// 0x10BB60 StaticDestructors_10BB60(): runs the static destructors of one source file: func_10B8F0 (0x10B8F0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10BB60, StaticDestructors_10BB60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10B8F0u, {0, 0xFFFFu});
    retVoid(ctx);
}
