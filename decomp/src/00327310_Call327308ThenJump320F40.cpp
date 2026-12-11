// 0x327310 Call327308ThenJump320F40 (a): calls 0x327308(a), then tail jumps to 0x320F40 with a0 = a
#include "decomp_d.h"

PS2X_DECOMP(0x327310, Call327308ThenJump320F40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x327308u, {a});
    setReg(ctx, 4, a);
    tailJump(ctx, 0x320F40u);
}
