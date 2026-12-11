// 0x2F9CD8 CallMember68_302CC8 (obj, ...): calls 0x302CC8(&obj->+0x40->+0x68, the rest unchanged); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F9CD8, CallMember68_302CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x302CC8u, {g.ld32(arg(ctx, 0) + 0x40) + 0x68});
    ret(ctx, 1);
}
