// 0x303218 Call24DB70On5C02D0 (a, b, c, d): returns 0x24DB70(0x5C02D0, a, b, c, d)
#include "decomp_d.h"

PS2X_DECOMP(0x303218, Call24DB70On5C02D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x24DB70u, {0x5C02D0u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    retVoid(ctx);
}
