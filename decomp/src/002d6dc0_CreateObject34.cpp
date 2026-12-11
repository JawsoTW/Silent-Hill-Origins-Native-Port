// 0x2D6DC0 CreateObject34 (arg): allocates 0x34 bytes (alloc hook, tag 0x30900) and calls 0x2D6E50(object, arg) even if the
// allocation failed, as the game does; returns the object
#include "decomp_d.h"

PS2X_DECOMP(0x2D6DC0, CreateObject34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t param = arg(ctx, 0);
    const uint32_t obj = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {0x34u, 0x30900u});
    jal(rdram, ctx, runtime, 0x2D6E50u, {obj, param});
    ret(ctx, obj);
}
