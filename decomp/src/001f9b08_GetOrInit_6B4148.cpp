// 0x1F9B08 GetOrInit_6B4148(): the object at 0x6B4148; the first time (its first word is 0) it is set up with
// 0x1FAC38(obj, 0x6A2D20). Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9B08, GetOrInit_6B4148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kObj = 0x6B4148u;
    if (g.ld32(kObj) == 0)
        call(rdram, ctx, runtime, 0x1FAC38u, {kObj, 0x6A2D20u});
    ret(ctx, kObj);
}
