// 0x2A4348 GetSingleton735F00 (): the object at 0x735F00, set up on first use: 0x29BCC8(), then 0x1FAC18(it, 0x6AE2A8, 0x735EC0);
// returns it
#include "decomp_d.h"

PS2X_DECOMP(0x2A4348, GetSingleton735F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = 0x735F00u;
    if (g.ld32(obj) == 0)
    {
        jal(rdram, ctx, runtime, 0x29BCC8u);
        jal(rdram, ctx, runtime, 0x1FAC18u, {obj, 0x6AE2A8u, 0x735EC0u});
    }
    ret(ctx, obj);
}
