// 0x2B2AA8 DestroyObject2B2AA8 (obj): 0x2C5180(obj + 0x37C), 0x2B4B40(obj->+0x40C), 0x2B4B40(obj->+0x418), then the free hook
// (0x7310D4)(obj); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2B2AA8, DestroyObject2B2AA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2C5180u, {obj + 0x37C});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(obj + 0x40C)});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(obj + 0x418)});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
