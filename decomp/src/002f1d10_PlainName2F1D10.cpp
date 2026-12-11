// 0x2F1D10 PlainName2F1D10 (s): 1 when s has no '?' or '*' and no character below 0x20 (signed, so bytes 0x80+ count as below),
// else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F1D10, PlainName2F1D10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    for (;; ++p)
    {
        const int32_t c = static_cast<int8_t>(g.ld8(p));
        if (c == 0)
            break;
        if (c == '?' || c == '*' || c < 0x20)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
