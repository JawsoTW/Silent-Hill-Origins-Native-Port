// 0x2DC1D8 CallAllocHook (...): calls the hook at 0x7310D0 with the caller's arguments; returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DC1D8, CallAllocHook, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(kAllocHook))), retVoid(ctx));
}
