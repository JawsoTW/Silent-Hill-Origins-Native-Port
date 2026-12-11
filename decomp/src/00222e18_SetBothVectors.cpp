// 0x222E18 SetBothVectors(obj, p): copies 12 bytes from p to obj+0xC and to obj+0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x222E18, SetBothVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint32_t t2 = g.ld32(p + 8);
    g.stu64(obj + 0xC, t1);
    g.st32(obj + 0x14, t2);
    const uint64_t t3 = g.ldu64(p);
    const uint32_t t4 = g.ld32(p + 8);
    g.stu64(obj, t3);
    g.st32(obj + 8, t4);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
