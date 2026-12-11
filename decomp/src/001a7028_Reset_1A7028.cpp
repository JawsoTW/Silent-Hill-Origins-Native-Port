// 0x1A7028 Reset_1A7028(obj): obj+0x84 = 0, then 0x1A9048(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7028, Reset_1A7028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x84u, 0);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x1A9048u, {obj});
    retVoid(ctx);
}
