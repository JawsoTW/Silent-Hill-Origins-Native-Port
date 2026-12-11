// 0x125EB8 CallIfReady_125EB8(obj): when obj->+0xC70 is set and its +0x1C is set, func_104D18
// (0x104D18)(obj->+0xC70); returns what that returns, 0 when +0x1C is 0 (v0 is left as it was when +0xC70 is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125EB8, CallIfReady_125EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = g.ld32(arg(ctx, 0) + 0xC70);
    setReg(ctx, 4, target);
    if (target != 0)
    {
        const uint32_t ready = g.ld32(target + 0x1C);
        setReg(ctx, 2, ready);
        if (ready != 0)
            call(rdram, ctx, runtime, 0x104D18u);
    }
    retVoid(ctx);
}
