// 0x1AA030 Init1A9600At_D0(obj): 0x1A9600(obj + 0xD0, 0x20, 0x40, 0x40).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA030, Init1A9600At_D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1A9600u, {arg(ctx, 0) + 0xD0u, 0x20u, 0x40u, 0x40u});
    retVoid(ctx);
}
