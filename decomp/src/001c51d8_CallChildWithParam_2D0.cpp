// 0x1C51D8 CallChildWithParam_2D0(obj): o = obj+0x2D0; o's method at (o+0x258)+0xE4 (this-offset the s16 at +0xE0)
// with (o + offset, the word at 0x339878 + (obj+0x2D8) * 4, o).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C51D8, CallChildWithParam_2D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t o = g.ld32(obj + 0x2D0u);
    const uint32_t slot = (g.ld32(obj + 0x2D8u) << 2) + 0x339878u;
    const uint32_t cls = g.ld32(o + 0x258u);
    setReg(ctx, 6, o);
    setReg(ctx, 2, slot);
    setReg(ctx, 5, g.ld32(slot));
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0xE0u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0xE4u));
    retVoid(ctx);
}
