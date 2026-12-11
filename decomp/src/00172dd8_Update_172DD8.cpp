// 0x172DD8 Update_172DD8(obj, ...): func_1727F0 (0x1727F0)(obj, ...), then returns StopSound54_1761F0
// (0x1761F0)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172DD8, Update_172DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1727F0u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1761F0u);
    retVoid(ctx);
}
