// 0x13B928 CallIfFieldC_13B928(obj): func_13B950 (0x13B950)(obj, obj->+0xC) when that is set; returns what
// that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B928, CallIfFieldC_13B928, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = g.ld32(arg(ctx, 0) + 0xC);
    setReg(ctx, 5, item);
    if (item != 0)
        call(rdram, ctx, runtime, 0x13B950u);
    retVoid(ctx);
}
