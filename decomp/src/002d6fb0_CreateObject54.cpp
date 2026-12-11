// 0x2D6FB0 CreateObject54 (): allocates 0x54 bytes (alloc hook, tag 0x30900) and, if that worked, initialises them with
// 0x2D7048; returns the object or 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D6FB0, CreateObject54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {0x54u, 0x30900u});
    if (obj != 0)
        jal(rdram, ctx, runtime, 0x2D7048u, {obj});
    ret(ctx, obj);
}
