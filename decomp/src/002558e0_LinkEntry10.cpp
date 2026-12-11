// 0x2558E0 LinkEntry10(obj, value): puts the entry (index + the base at gp-0x7A44) at the front of obj's list at
// +0x10; entry+0 = obj; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2558E0, LinkEntry10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(gp - 0x7A44);
    const uint32_t t2 = g.ld32(obj + 0x10);
    g.st32(value + t1 + 4, t2);
    g.st32(value + t1 + 8, obj + 0x10);
    const uint32_t t3 = g.ld32(obj + 0x10);
    g.st32(t3 + 4, value + t1 + 4);
    g.st32(obj + 0x10, value + t1 + 4);
    g.st32(value + t1, obj);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
