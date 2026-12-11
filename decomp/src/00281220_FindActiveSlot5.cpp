// 0x281220 FindActiveSlot5(obj, outA, outB): looks through the two 64-byte entries of obj's plugin array (obj + the
// offset at gp - 0x77E8) for one whose +0x20 is 5; *outA / *outB (when given) = its +0 / +4 (read from address 0 when
// none matches, as the original does); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281220, FindActiveSlot5, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), outA = arg(ctx, 1), outB = arg(ctx, 2);
    const uint32_t entries = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 9, 5);
    setReg(ctx, 8, entries);
    uint32_t i = 0, found = 0;
    for (;;)
    {
        const uint32_t entry = entries + (i << 6);
        const uint32_t state = g.ld32(entry + 0x20u);
        setReg(ctx, 2, entry);
        setReg(ctx, 3, state);
        if (state == 5)
        {
            found = entry;
            break;
        }
        i = (i + 1u) & 0xFFu;
        setReg(ctx, 2, i << 6);
        if (!(i < 2u))
            break;
    }
    setReg(ctx, 7, i);
    setReg(ctx, 3, found);
    if (reg64(ctx, 5) != 0)
    {
        const uint32_t v = g.ld32(found);
        setReg(ctx, 2, v);
        g.st32(outA, v);
    }
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t v = g.ld32(found + 4u);
        setReg(ctx, 2, v);
        g.st32(outB, v);
    }
    return ret(ctx, obj);
}
