// 0x2601D8 CopyFlagBit6(obj, p): p+0x2A (byte) = bit 6 of obj->+0x18->+8; returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2601D8, CopyFlagBit6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x18);
    const uint32_t t2 = (g.ld32(t1 + 8) >> 6) & 1;
    g.st8(p + 0x2A, static_cast<uint8_t>(t2));
    ret(ctx, t2);
}
