// 0x2A41E8 GetSingleton735EF0 (): the object at 0x735EF0, set up on first use: 0x29A758(), then 0x1FABF0(it, 0x6AE290, 0x6AE2A0, 1);
// returns it
#include "decomp_d.h"

PS2X_DECOMP(0x2A41E8, GetSingleton735EF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = 0x735EF0u;
    if (g.ld32(obj) == 0)
    {
        jal(rdram, ctx, runtime, 0x29A758u);
        jal(rdram, ctx, runtime, 0x1FABF0u, {obj, 0x6AE290u, 0x6AE2A0u, 1u});
    }
    ret(ctx, obj);
}
