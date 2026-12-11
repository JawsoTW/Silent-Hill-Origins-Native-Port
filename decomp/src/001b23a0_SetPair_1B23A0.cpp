// 0x1B23A0 SetPair_1B23A0(x): 0x1FF260(x, 0x6F8918, 0, 10), then 0x1FF260(x, 0x6F8910, 0, 32000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B23A0, SetPair_1B23A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {x, 0x6F8918u, 0, 10});
    call(rdram, ctx, runtime, 0x1FF260u, {x, 0x6F8910u, 0, 0x7D00u});
    retVoid(ctx);
}
