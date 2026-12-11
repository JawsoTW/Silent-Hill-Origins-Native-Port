// 0x1CDBC0 ReplaceState11_1CDC18(obj): looks through the 6 states at obj+0x278 for the first 11: it becomes the
// word at obj+0x274 and, unless it was the last state, that is all (returns it). Otherwise (no 11, or only the last)
// 0x1CDC18(obj) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CDBC0, ReplaceState11_1CDC18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kStates = 0x278u, kNew = 0x274u, kCount = 6, kWanted = 11;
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
    call(rdram, ctx, runtime, 0x1CDC18u);
    retVoid(ctx);
}
