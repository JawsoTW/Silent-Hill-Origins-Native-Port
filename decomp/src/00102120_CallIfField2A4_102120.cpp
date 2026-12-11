// 0x102120 CallIfField2A4_102120(obj): when obj->+0x2A4 is set, func_250BC8 (0x250BC8)(obj->+0xF0) and
// returns what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102120, CallIfField2A4_102120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld32(obj + 0x2A4);
    setReg(ctx, 2, flag);
    if (flag != 0)
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xF0)});
    retVoid(ctx);
}
