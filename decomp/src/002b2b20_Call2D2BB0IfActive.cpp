// 0x2B2B20 Call2D2BB0IfActive (obj): calls 0x2D2BB0(obj) when obj->+0x70->+0xC is set; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2B2B20, Call2D2BB0IfActive, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(g.ld32(obj + 0x70) + 0xC) != 0)
        jal(rdram, ctx, runtime, 0x2D2BB0u);
    ret(ctx, obj);
}
