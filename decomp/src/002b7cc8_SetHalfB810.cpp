// 0x2B7CC8 SetHalfB810(value, value2, value3): the 16-bit entry (b & 0xFFFF) of the table at p+0xB810 = value;
// returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B7CC8, SetHalfB810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1), value3 = arg(ctx, 2);
    g.st16(value + 0xB810 + ((value2 & 0xFFFFu) << 1), static_cast<uint16_t>(value3));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
