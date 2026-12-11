// 0x1B28A0 SetChildOn_15C(obj, i): for child o = obj+0x15C + i*4 (when set): o's method at (o+0x258)+0x6C
// (this-offset the s16 at +0x68) with (o + offset, 1, o).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B28A0, SetChildOn_15C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t at = arg(ctx, 0) + (arg(ctx, 1) << 2);
    const uint32_t o = g.ld32(at + 0x15Cu);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, o);
    setReg(ctx, 4, at);
    if (o != 0)
    {
        const uint32_t cls = g.ld32(o + 0x258u);
        setReg(ctx, 2, cls);
        setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x68u)))));
        call(rdram, ctx, runtime, g.ld32(cls + 0x6Cu));
    }
    retVoid(ctx);
}
