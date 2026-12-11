// 0x29FC50 CountLeadingZeros(x): the number of leading zero bits of the 32-bit x (32 for 0), by halving steps.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29FC50, CountLeadingZeros, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t x = arg(ctx, 0), n = 0;
    if ((x & 0xFFFF0000u) == 0) { n = 16; x <<= 16; }
    if ((x & 0xFF000000u) == 0) { n += 8; x <<= 8; }
    if ((x & 0xF0000000u) == 0) { n += 4; x <<= 4; }
    if ((x & 0xC0000000u) == 0) { n += 2; x <<= 2; }
    setReg(ctx, 3, 0x40000000u);
    if (x & 0x80000000u)
        return ret(ctx, n);
    ++n;
    setReg(ctx, 3, x & 0x40000000u);
    return ret(ctx, (x & 0x40000000u) ? n : 32u);
}
