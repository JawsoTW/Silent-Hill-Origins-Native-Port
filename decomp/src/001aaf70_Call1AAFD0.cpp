// 0x1AAF70 Call1AAFD0(...): passes its arguments on to 0x1AAFD0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAF70, Call1AAFD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1AAFD0u);
    retVoid(ctx);
}
