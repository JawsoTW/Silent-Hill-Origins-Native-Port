// 0x2D9880 Call2D8BA0AndRelease34 (obj): 0x2D8BA0(obj); then, if obj->+0x34 is set, 0x2267A0(obj->+0x34, obj->+0x10->+8, 0); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D9880, Call2D8BA0AndRelease34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2D8BA0u);
    const uint32_t p = g.ld32(obj + 0x34);
    setReg(ctx, 4, p);
    setReg(ctx, 6, 0);
    if (p != 0)
        jal(rdram, ctx, runtime, 0x2267A0u, {p, g.ld32(g.ld32(obj + 0x10) + 8), 0u});
    ret(ctx, obj);
}
