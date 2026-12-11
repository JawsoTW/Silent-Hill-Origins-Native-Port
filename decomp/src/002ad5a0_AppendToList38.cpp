// 0x2AD5A0 AppendToList38(obj, value): adds value to the array at obj+0x38 (count at +0x3C); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AD5A0, AppendToList38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x3C);
    const uint32_t t2 = g.ld32(obj + 0x38);
    g.st32(t2 + (t1 << 2), value);
    g.st32(obj + 0x3C, t1 + 1);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
