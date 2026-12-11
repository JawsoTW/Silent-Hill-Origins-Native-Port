// 0x1B53D0 Refresh_1B53D0(obj): method 0xFC (vtable at +0x258) with 0 on obj+0x37C and on obj+0x270, then obj+0x26C =
// 0x1F3648(the name at obj+0x340 + (obj+0x264 - 1) * 4, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B53D0, Refresh_1B53D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t off : {0x37Cu, 0x270u})
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u)))), 0, item});
    }
    const uint32_t at = obj + ((g.ld32(obj + 0x264u) - 1u) << 2);
    g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(at + 0x340u), 0}));
    retVoid(ctx);
}
