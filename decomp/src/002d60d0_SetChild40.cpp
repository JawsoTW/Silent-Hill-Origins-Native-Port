// 0x2D60D0 SetChild40 (obj, child): 0x2D6988(child), 0x2D68E8(the old child) when there was one, then obj->+0x40 = child;
// returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D60D0, SetChild40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), child = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2D6988u, {child});
    const uint32_t old = g.ld32(obj + 0x40);
    if (old != 0)
        jal(rdram, ctx, runtime, 0x2D68E8u, {old});
    g.st32(obj + 0x40, child);
    ret(ctx, 1);
}
