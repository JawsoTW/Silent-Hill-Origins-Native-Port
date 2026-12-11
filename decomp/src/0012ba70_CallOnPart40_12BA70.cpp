// 0x12BA70 CallOnPart40_12BA70(obj, ...): func_123028 (0x123028)(obj + 0x40, ...); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BA70, CallOnPart40_12BA70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 4, arg(ctx, 0) + 0x40);
    call(rdram, ctx, runtime, 0x123028u);
    retVoid(ctx);
}
