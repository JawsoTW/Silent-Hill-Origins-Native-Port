// 0x2EF6E0 IncrementChild40(obj): obj->+0x14->+0x40 += 1; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EF6E0, IncrementChild40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x14);
    const uint32_t t2 = g.ld32(t1 + 0x40) + 1;
    g.st32(t1 + 0x40, t2);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
