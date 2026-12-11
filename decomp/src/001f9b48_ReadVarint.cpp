// 0x1F9B48 ReadVarint(p, out): reads a number stored 7 bits per byte, low bits first, bit 0x80 = more follow; *out =
// it; returns the address after it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9B48, ReadVarint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint8_t b = g.ld8(p++);
    uint32_t value = b & 0x7Fu, shift = 0;
    while (b & 0x80u)
    {
        b = g.ld8(p++);
        shift += 7;
        value |= (b & 0x7Fu) << (shift & 31); // the EE shifts by the low 5 bits
    }
    g.st32(arg(ctx, 1), value);
    ret(ctx, p);
}
