// 0x307448 Call307280ReturnOut (a, &out, ...): calls 0x307280 with the same arguments; returns *out
#include "decomp_d.h"

PS2X_DECOMP(0x307448, Call307280ReturnOut, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x307280u);
    ret(ctx, g.ld32(out));
}
