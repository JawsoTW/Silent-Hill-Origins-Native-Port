// 0x13C360 GetPart40Vec10(obj, p): copies the 12 bytes at +0x10 of obj->+0x40 to p (any alignment); returns
// obj->+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C360, GetPart40Vec10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x10);
    const uint32_t t3 = g.ld32(t1 + 0x18);
    g.stu64(p, t2);
    g.st32(p + 8, t3);
    ret(ctx, t1);
}
