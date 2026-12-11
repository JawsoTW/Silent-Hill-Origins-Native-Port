// 0x322A30 DoubleToIntRounded(x): the size of the double x (a 64-bit register; its sign is ignored) as an integer:
// 0 below 2^-53 or so, 9999 from 2^13 up. Small values are shifted right, the last two bits dropped and rounded up
// only when both are set. Quirks kept from the original: the shift count is taken mod 64 (an exponent of -1 shifts
// by 63), and a big value shifted left keeps only its low 32 bits.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x322A30, DoubleToIntRounded, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    const int64_t e = static_cast<int64_t>((x << 1) >> 53) - 0x433;
    if (e < -0x35)
        return ret(ctx, 0);
    if (!(e < 0xD))
        return ret(ctx, 0x270F);
    uint64_t m = ((x << 12) >> 12) | (1ull << 52);
    if (e >= 0)
        m <<= static_cast<uint32_t>(e) & 63;
    else
    {
        m >>= static_cast<uint32_t>(-e - 2) & 63;
        m = (m & 3) != 3 ? m >> 2 : (m >> 2) + 1;
    }
    ret(ctx, static_cast<uint32_t>(m));
}
