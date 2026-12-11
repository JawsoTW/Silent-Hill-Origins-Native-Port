// 0x165ED0 StaticDestructors_165ED0(): runs the static destructors of one source file: func_164EC0 (0x164EC0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165ED0, StaticDestructors_165ED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x164EC0u, {0, 0xFFFFu});
    retVoid(ctx);
}
