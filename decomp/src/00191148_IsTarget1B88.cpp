// 0x191148 IsTarget1B88(a, obj): p = 0x1D8030(the arguments as they came)->+0x14; 0 when there is no p, or unless
// obj->+0x50 == 5 and obj->+0x54 == 14; then 1 when obj->+0x58 == p->+0x1B88, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191148, IsTarget1B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t p = g.ld32(r + 0x14);
    if (p == 0 || g.ld32(obj + 0x50) != 5 || g.ld32(obj + 0x54) != 14)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t want = g.ld32(p + 0x1B88);
    ret(ctx, g.ld32(obj + 0x58) == want ? 1u : 0u);
}
