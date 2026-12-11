// 0x2DD108 Call2DF588Then2DF538_2DD108 (a, b, c): 0x2DF588(a, b, c), then 0x2DF538(a, c); returns a
#include "decomp_d.h"

PS2X_DECOMP(0x2DD108, Call2DF588Then2DF538_2DD108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), c = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2DF588u);
    jal(rdram, ctx, runtime, 0x2DF538u, {a, c});
    ret(ctx, a);
}
