// 0x31A268 RoundDigits16(digits, n): 0x317740 RoundDigits for 16-bit characters (compares unsigned), same quirks.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x31A268, RoundDigits16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t digits = arg(ctx, 0);
    int32_t i = static_cast<int32_t>(arg(ctx, 1));
    if (i <= 0)
        return ret(ctx, 1);
    --i;
    if (g.ld16(digits + (static_cast<uint32_t>(i) << 1)) < '5')
        return ret(ctx, 1);
    g.st16(digits + (static_cast<uint32_t>(i) << 1), '0');
    while (--i > 0 && g.ld16(digits + (static_cast<uint32_t>(i) << 1)) == '9')
        g.st16(digits + (static_cast<uint32_t>(i) << 1), '0');
    const uint32_t p = digits + (static_cast<uint32_t>(i) << 1);
    const uint16_t c = g.ld16(p);
    if (c == '9')
        return ret(ctx, 0);
    g.st16(p, static_cast<uint16_t>(c + 1));
    ret(ctx, 1);
}
