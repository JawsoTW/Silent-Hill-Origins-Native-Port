// 0x175018 CallOnPart5C_175018(obj): when obj->+0x80 is set, CallOnMain_10F280 (0x10F280)(obj + 0x5C, obj->+0x80);
// returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x175018, CallOnPart5C_175018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t y = g.ld32(obj + 0x80);
    setReg(ctx, 5, y);
    if (y != 0)
        call(rdram, ctx, runtime, 0x10F280u, {obj + 0x5Cu});
    retVoid(ctx);
}
