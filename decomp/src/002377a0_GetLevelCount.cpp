// 0x2377A0 GetLevelCount(out, obj): 0 when obj has nothing at +4; else 1, with *out = 1, or (when flag 0x80 of the
// byte at +0x23 is set and obj has plugin data at obj + the offset in 0x6B416C) the byte at +0x16 of it / 4 + 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2377A0, GetLevelCount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t offset = g.ld32(0x6B416Cu);
    const uint32_t data = obj + offset;
    const uint32_t w4 = g.ld32(obj + 4u);
    setReg(ctx, 3, w4);
    setReg(ctx, 6, data);
    if (w4 == 0)
        return ret(ctx, 0);
    if ((g.ld8(obj + 0x23u) & 0x80u) == 0 || data == 0)
    {
        g.st32(out, 1);
        return ret(ctx, 1);
    }
    g.st32(out, (g.ld8(data + 0x16u) >> 2) + 1u);
    return ret(ctx, 1);
}
