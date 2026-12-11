// 0x263720 ClearSlotField40(): 0x25EE28 SetSlotField40(0) (a1.. passed through).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x263720, ClearSlotField40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x25EE28u, {0});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
