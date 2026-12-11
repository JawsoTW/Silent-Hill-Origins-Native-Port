// 0x1F9B90 ReadSVarint(p, out): reads a signed LEB128 number at p (7 bits a byte, low first, bit 0x80 = more; sign
// from bit 0x40 of the last byte when fewer than 32 bits were read) into *out; returns p after it. Shifts use the
// low 5 bits of the count, as the EE's sllv.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9B90, ReadSVarint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint32_t shift = 0, v = 0, b;
    do
    {
        b = g.ld8(p++);
        v |= (b & 0x7Fu) << (shift & 31u);
        shift += 7;
    } while (b & 0x80u);
    if (shift < 32 && (b & 0x40u))
        v |= 0xFFFFFFFFu << (shift & 31u);
    g.st32(arg(ctx, 1), v);
    ret(ctx, p);
}
