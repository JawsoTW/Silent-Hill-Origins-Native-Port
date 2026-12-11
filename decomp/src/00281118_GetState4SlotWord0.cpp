// 0x281118 GetState4SlotWord0(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word
// at +0x0 of the first whose +0x20 is 4. Quirk of the original: if neither is, it returns the word at address 0x0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281118, GetState4SlotWord0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 4)
        {
            found = slots + (i << 6);
            break;
        }
    ret(ctx, g.ld32(found + 0x0));
}
