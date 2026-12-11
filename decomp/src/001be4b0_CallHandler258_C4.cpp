// 0x1BE4B0 CallHandler258_C4(obj): o = obj+0x280; calls o's handler (method at (o+0x258)+0xC4, this-offset the s16
// at +0xC0) with (o + offset, obj+0x2CC, o).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE4B0, CallHandler258_C4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t o = g.ld32(obj + 0x280u);
    const uint32_t cls = g.ld32(o + 0x258u);
    const uint32_t fn = g.ld32(cls + 0xC4u);
    setReg(ctx, 6, o);
    setReg(ctx, 5, g.ld32(obj + 0x2CCu));
    setReg(ctx, 2, cls);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0xC0u)))));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
