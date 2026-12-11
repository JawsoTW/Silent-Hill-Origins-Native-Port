// 0x1CAE98 Show264AndSet44Slots(obj): obj+0x20 = 0. If obj+0x26C is 0: 0x1748D8(obj+0x264 word, flag) with flag =
// obj+0x268, flipped (^1) when obj+0x270 is set; else 0x174888(obj+0x264 word). Then in the object h at obj+0x44
// (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 = 1. Returns h (from the store
// before the last).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CAE98, Show264AndSet44Slots, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const uint32_t hidden = g.ld32(obj + 0x26Cu);
    setReg(ctx, 2, hidden);
    if (hidden == 0)
    {
        const uint32_t flip = g.ld32(obj + 0x270u);
        setReg(ctx, 2, flip);
        uint32_t flag = g.ld32(obj + 0x268u);
        if (flip != 0)
        {
            setReg(ctx, 2, flag);
            flag ^= 1u;
        }
        setReg(ctx, 5, flag);
        call(rdram, ctx, runtime, 0x1748D8u, {g.ld32(obj + 0x264u), flag});
    }
    else
    {
        setReg(ctx, 4, g.ld32(obj + 0x264u));
        call(rdram, ctx, runtime, 0x174888u);
    }
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    const uint32_t h = g.ld32(obj + 0x44u);
    g.st32(h + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    ret(ctx, h);
}
