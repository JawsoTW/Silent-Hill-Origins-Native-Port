// 0x2E3E48 InitWithTwo2E3E48 (obj, b, c): 0x2DF538(obj, c) with the other registers passed through, then 0x2DF588(obj, b); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E3E48, InitWithTwo2E3E48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2DF538u, {obj, c});
    jal(rdram, ctx, runtime, 0x2DF588u, {obj, b});
    ret(ctx, obj);
}
