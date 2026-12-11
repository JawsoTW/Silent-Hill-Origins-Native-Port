// 0x317740 RoundDigits(digits, n): rounds the n ASCII digits at digits to n - 1: if the last is '5' or more (as a
// signed char) it becomes '0' and the carry runs back over '9's (each made '0'). Returns 1, or 0 when the carry
// reaches a '9' at the first digit. Quirks of the original: that first '9' is left as it is, and with n = 1 the carry
// lands on the byte before digits.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x317740, RoundDigits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t digits = arg(ctx, 0);
    int32_t i = static_cast<int32_t>(arg(ctx, 1));
    if (i <= 0)
        return ret(ctx, 1);
    --i;
    if (static_cast<int8_t>(g.ld8(digits + i)) < '5')
        return ret(ctx, 1);
    g.st8(digits + i, '0');
    while (--i > 0 && g.ld8(digits + i) == '9')
        g.st8(digits + i, '0');
    const uint32_t p = digits + static_cast<uint32_t>(i);
    const uint8_t c = g.ld8(p);
    if (c == '9')
        return ret(ctx, 0);
    g.st8(p, static_cast<uint8_t>(c + 1));
    ret(ctx, 1);
}
