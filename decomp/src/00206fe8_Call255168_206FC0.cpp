// 0x206FE8 Call255168_206FC0(a, b): 0x255168(a, 0x206FC0, b).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206FE8, Call255168_206FC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 0x206FC0u);
    call(rdram, ctx, runtime, 0x255168u);
    retVoid(ctx);
}
