// 0x1CF608 ReplaceState14_1CF660(obj): as 0x1CDBC0 with the 3 states at obj+0x290, the value 14 and the new word at
// obj+0x28C; the call is 0x1CF660(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF608, ReplaceState14_1CF660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kStates = 0x290u, kNew = 0x28Cu, kCount = 3, kWanted = 14;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 6, kCount - 1);
    setReg(ctx, 7, kWanted);
    for (uint32_t k = 0; k < kCount; ++k)
    {
        const uint32_t state = obj + kStates + k * 4u;
        if (g.ld32(state) != kWanted)
            continue;
        const uint32_t v = g.ld32(obj + kNew);
        g.st32(state, v);
        if (k != kCount - 1)
        {
            setReg(ctx, 5, k);
            ret(ctx, v);
            return;
        }
        break;
    }
    setReg(ctx, 5, kCount);
    call(rdram, ctx, runtime, 0x1CF660u);
    retVoid(ctx);
}
