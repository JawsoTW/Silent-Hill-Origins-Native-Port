// 0x200F70 Call1FE338_6A3640(a): 0x1FE338(a, 0x6A3640).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200F70, Call1FE338_6A3640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE338u, {arg(ctx, 0), 0x6A3640u});
    retVoid(ctx);
}
