// 0x19DA00 CallWith19D988_19DA00(a0): func_22AC58 (0x22AC58)(a0, 0x19D988, 0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DA00, CallWith19D988_19DA00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0x19D988u);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x22AC58u);
    retVoid(ctx);
}
