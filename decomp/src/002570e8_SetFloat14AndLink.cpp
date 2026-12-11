// 0x2570E8 SetFloat14AndLink(obj, f12): obj+0x14 = f12. Then, if the camera has a frame (+4), 0x2264B8
// RwFrameUpdateObjects(frame). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2570E8, SetFloat14AndLink, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x14, farg(ctx, 0));
    if (const uint32_t owner = g.ld32(obj + 4); owner != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {owner});
    ret(ctx, obj);
}
