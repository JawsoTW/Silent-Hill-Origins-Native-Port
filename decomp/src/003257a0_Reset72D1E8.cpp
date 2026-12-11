// 0x3257A0 Reset72D1E8 (): clears the word at 0x6875DC and memset(0x72D1E8, 0, 4); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3257A0, Reset72D1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6875DCu, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x72D1E8u, 0u, 4u});
    ret(ctx, 0);
}
