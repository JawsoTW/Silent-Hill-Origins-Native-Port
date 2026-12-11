// 0x2E3DF0 Attach4C (obj, x): when 0x2DAE40(x, obj, 1) works, stores x where obj->+0x4C points and returns obj; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E3DF0, Attach4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2DAE40u, {x, obj, 1u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(obj + 0x4C), x);
    ret(ctx, obj);
}
