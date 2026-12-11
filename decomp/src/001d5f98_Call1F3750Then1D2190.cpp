// 0x1D5F98 Call1F3750Then1D2190(...): 0x1F3750(...), then 0x1D2190 with the registers as that call left them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5F98, Call1F3750Then1D2190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F3750u);
    call(rdram, ctx, runtime, 0x1D2190u);
    retVoid(ctx);
}
