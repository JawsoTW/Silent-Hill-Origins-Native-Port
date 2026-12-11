// 0x194D98 StaticDestructors_194D98(): runs the static destructors of one source file: func_194C68 (0x194C68)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194D98, StaticDestructors_194D98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x194C68u, {0, 0xFFFFu});
    retVoid(ctx);
}
