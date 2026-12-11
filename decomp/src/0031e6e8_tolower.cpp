// 0x31E6E8 tolower(c): c + 0x20 when newlib's character table (0x6B11D0) marks c upper case, else c.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x31E6E8, tolower, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t c = arg(ctx, 0);
    ret(ctx, (g.ld8(0x6B11D1u + c) & 1u) ? c + 0x20 : c);
}
