// 0x323A30 Call3229F8IfSet (unused, unused, p): calls 0x3229F8(p) when p is set; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x323A30, Call3229F8IfSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t p = arg(ctx, 2);
    setReg(ctx, 4, p);
    if (p != 0)
        jal(rdram, ctx, runtime, 0x3229F8u, {p});
    ret(ctx, 1);
}
