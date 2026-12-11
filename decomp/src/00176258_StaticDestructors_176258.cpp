// 0x176258 StaticDestructors_176258(): runs the static destructors of one source file: func_175F60 (0x175F60)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x176258, StaticDestructors_176258, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175F60u, {0, 0xFFFFu});
    retVoid(ctx);
}
