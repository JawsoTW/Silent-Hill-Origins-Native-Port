// 0x200F40 Find1FE338Then255658(a): p = 0x1FE338(a, 0x6A3640); when p is not 0, returns 0x255658(p); else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200F40, Find1FE338Then255658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE338u, {arg(ctx, 0), 0x6A3640u});
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x255658u);
    }
    retVoid(ctx);
}
