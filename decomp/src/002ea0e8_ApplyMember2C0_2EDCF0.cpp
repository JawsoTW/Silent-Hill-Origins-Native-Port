// 0x2EA0E8 ApplyMember2C0_2EDCF0 (obj, unused, &in): calls 0x2EDCF0(&obj->+0x2C0, *in); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EA0E8, ApplyMember2C0_2EDCF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2EDCF0u, {obj + 0x2C0, g.ld32(arg(ctx, 2))});
    ret(ctx, obj);
}
