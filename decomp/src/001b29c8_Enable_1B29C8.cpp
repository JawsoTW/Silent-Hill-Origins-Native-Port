// 0x1B29C8 Enable_1B29C8(obj, on, x): turning on (when +0x228 is 0) sets 0x6F8918 to 10 and 0x6F8910 to 32000 on obj
// (0x1FF260); turning off (when it is set) applies them (0x1FEC30) and clears +0x228. Then +0x228 = x, +0x23C = -1
// and +0x230 = -1.0f.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B29C8, Enable_1B29C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 2);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 6, 0);
        if (g.ld32(obj + 0x228u) == 0)
        {
            call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8918u, 0, 10});
            call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8910u, 0, 0x7D00u});
        }
    }
    else if (g.ld32(obj + 0x228u) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8918u});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8910u});
        g.st32(obj + 0x228u, 0);
    }
    else
        setReg(ctx, 4, obj);
    ctx->f[0] = -1.0f;
    g.st32(obj + 0x228u, x);
    g.st32(obj + 0x23Cu, 0xFFFFFFFFu);
    g.stf(obj + 0x230u, -1.0f);
    ret(ctx, 0xFFFFFFFFu);
}
