// 0x17B8D0 CallReturn1_17B8D0(...): func_1D9A00 (0x1D9A00)(...) with the same arguments; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B8D0, CallReturn1_17B8D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D9A00u);
    ret(ctx, 1);
}
