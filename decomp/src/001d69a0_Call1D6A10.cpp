// 0x1D69A0 Call1D6A10(...): passes its arguments on to 0x1D6A10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D69A0, Call1D6A10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D6A10u);
    retVoid(ctx);
}
