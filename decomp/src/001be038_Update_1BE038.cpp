// 0x1BE038 Update_1BE038(obj): 0x1BB4F0, 0x1BE250, 0x1BBAB0 and 0x1BB5B0 on obj, in that order.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE038, Update_1BE038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t fn : {0x1BB4F0u, 0x1BE250u, 0x1BBAB0u, 0x1BB5B0u})
        call(rdram, ctx, runtime, fn, {obj});
    retVoid(ctx);
}
