// 0x203710 StrHashShiftXor(s): 0 for a null s (whole register tested); else h = 0, and for each char (signed)
// h = (h << 1) ^ c.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203710, StrHashShiftXor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    uint32_t h = 0;
    for (uint32_t p = arg(ctx, 0);; ++p)
    {
        const int8_t c = static_cast<int8_t>(g.ld8(p));
        if (c == 0)
            break;
        h = (h << 1) ^ static_cast<uint32_t>(static_cast<int32_t>(c));
    }
    ret(ctx, h);
}
