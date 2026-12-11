// 0x1D6980 Call13C2F0At40(obj, ...): 0x13C2F0(obj + 0x40, ...).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6980, Call13C2F0At40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 4, arg(ctx, 0) + 0x40u);
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
