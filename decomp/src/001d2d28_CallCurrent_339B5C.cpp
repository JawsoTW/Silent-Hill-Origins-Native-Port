// 0x1D2D28 CallCurrent_339B5C(): for the object o at (word at 0x339B5C), when set, returns its method at (o+8)+0x84
// (this-offset the s16 at +0x80) called with (o + offset, o); otherwise 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2D28, CallCurrent_339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = g.ld32(0x339B5Cu);
    if (o == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t cls = g.ld32(o + 8u);
    setReg(ctx, 5, o);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x80u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0x84u));
    retVoid(ctx);
}
