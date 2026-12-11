// 0x256C08 IncrementHalfE(obj): the 16-bit count at obj+0xE += 1; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256C08, IncrementHalfE, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld16(obj + 0xE) + 1;
    g.st16(obj + 0xE, static_cast<uint16_t>(t1));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
