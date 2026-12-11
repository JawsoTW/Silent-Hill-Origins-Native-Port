// 0x125E90 CallIfFieldC70_125E90(obj): func_104738 (0x104738)(obj->+0xC70) when that is set; returns what
// that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125E90, CallIfFieldC70_125E90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = g.ld32(arg(ctx, 0) + 0xC70);
    setReg(ctx, 4, target);
    if (target != 0)
        call(rdram, ctx, runtime, 0x104738u);
    retVoid(ctx);
}
