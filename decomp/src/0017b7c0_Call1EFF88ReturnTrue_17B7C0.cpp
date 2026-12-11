// 0x17B7C0 Call1EFF88ReturnTrue_17B7C0(...): Call1F0C28_1EFF88 (0x1EFF88) with the same arguments; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B7C0, Call1EFF88ReturnTrue_17B7C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1EFF88u);
    ret(ctx, 1);
}
