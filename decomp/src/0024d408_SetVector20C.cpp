// 0x24D408 SetVector20C(obj, p): copies 20 bytes (any alignment) from p to obj+0xC; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24D408, SetVector20C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint64_t t2 = g.ldu64(p + 8);
    const uint32_t t3 = g.ldu32(p + 0x10);
    g.stu64(obj + 0xC, t1);
    g.stu64(obj + 0x14, t2);
    g.stu32(obj + 0x1C, t3);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
