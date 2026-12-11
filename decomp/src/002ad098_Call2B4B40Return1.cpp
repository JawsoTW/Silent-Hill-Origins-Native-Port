// 0x2AD098 Call2B4B40Return1 (...): calls 0x2B4B40 with the same arguments; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2AD098, Call2B4B40Return1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2B4B40u);
    ret(ctx, 1);
}
