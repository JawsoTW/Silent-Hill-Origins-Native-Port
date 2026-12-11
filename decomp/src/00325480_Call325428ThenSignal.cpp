// 0x325480 Call325428ThenSignal (...): calls 0x325428, then 0x321360(the word at 0x6875E4); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x325480, Call325428ThenSignal, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x325428u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E4u)});
    ret(ctx, 0);
}
