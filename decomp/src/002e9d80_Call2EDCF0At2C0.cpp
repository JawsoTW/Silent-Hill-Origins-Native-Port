// 0x2E9D80 Call2EDCF0At2C0 (obj): returns 0x2EDCF0(obj + 0x2C0)
#include "decomp_d.h"

PS2X_DECOMP(0x2E9D80, Call2EDCF0At2C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EDCF0u, {arg(ctx, 0) + 0x2C0});
    retVoid(ctx);
}
