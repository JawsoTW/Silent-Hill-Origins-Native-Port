// 0x3079B8 Call307310WithOwner (obj): calls 0x307310(obj->+8, obj); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x3079B8, Call307310WithOwner, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x307310u, {g.ld32(obj + 8), obj});
    ret(ctx, 1);
}
