// 0x2B4A18 CallFreeHookReturn1 (...): calls the hook at 0x7310D4 with the caller's arguments; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2B4A18, CallFreeHookReturn1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    jal(rdram, ctx, runtime, g.ld32(kFreeHook));
    ret(ctx, 1);
}
