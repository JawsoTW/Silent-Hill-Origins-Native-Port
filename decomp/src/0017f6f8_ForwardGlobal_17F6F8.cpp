// 0x17F6F8 ForwardGlobal_17F6F8(): returns func_10EAE0 (0x10EAE0)(the object at 0x3382F0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F6F8, ForwardGlobal_17F6F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x10EAE0u, {g.ld32(0x3382F0u)});
    retVoid(ctx);
}
