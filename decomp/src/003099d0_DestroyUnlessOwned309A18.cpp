// 0x3099D0 DestroyUnlessOwned309A18 (obj): calls 0x309A18(obj), then frees obj through the free hook (0x7310D4) unless obj->+0x0 is
// still set (its other argument registers as the first call left them); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x3099D0, DestroyUnlessOwned309A18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x309A18u, {obj});
    if (g.ld32(obj + 0x0) == 0)
        jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
