// 0x2AD538 AppendToList28(obj, value): adds value to the array at obj+0x28 (count at +0x2C); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AD538, AppendToList28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x2C);
    const uint32_t t2 = g.ld32(obj + 0x28);
    g.st32(t2 + (t1 << 2), value);
    g.st32(obj + 0x2C, t1 + 1);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
