// 0x17F510 ResetAll_17F510(): func_10E920, func_10EA00, func_10EAE0 and func_10EBC8 each (the object at
// 0x3382F0, 1.0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F510, ResetAll_17F510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t fn : {0x10E920u, 0x10EA00u, 0x10EAE0u, 0x10EBC8u})
    {
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, fn, {g.ld32(0x3382F0u)});
    }
    retVoid(ctx);
}
