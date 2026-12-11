// 0x2D72F8 Call2D6C50AndRelease30 (obj): 0x2D6C50(obj); then, if obj->+0x30 is set, 0x2264B8(obj->+0x30->+4); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D72F8, Call2D6C50AndRelease30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D6C50u);
    const uint32_t sub = g.ld32(obj + 0x30);
    if (sub != 0)
        jal(rdram, ctx, runtime, 0x2264B8u, {g.ld32(sub + 4)});
    ret(ctx, obj);
}
