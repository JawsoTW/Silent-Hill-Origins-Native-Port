// 0x1FAB00 GetOrInit_7354A0(): the object at 0x7354A0; the first time (its first word is 0) 0x1F9B08() runs and the
// object is set up with 0x1FAC18(obj, 0x6A2E30, 0x6B4148). Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAB00, GetOrInit_7354A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kObj = 0x7354A0u;
    if (g.ld32(kObj) == 0)
    {
        call(rdram, ctx, runtime, 0x1F9B08u);
        call(rdram, ctx, runtime, 0x1FAC18u, {kObj, 0x6A2E30u, 0x6B4148u});
    }
    ret(ctx, kObj);
}
