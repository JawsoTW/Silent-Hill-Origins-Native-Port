// 0x18B8E8 SetMatrix50(obj, p): copies the 64 bytes at p (any alignment) to obj+0x50 and sets obj+0x90 = 1; returns
// 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B8E8, SetMatrix50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint64_t t2 = g.ldu64(p + 8);
    const uint64_t t3 = g.ldu64(p + 0x10);
    const uint64_t t4 = g.ldu64(p + 0x18);
    g.stu64(obj + 0x50, t1);
    g.stu64(obj + 0x58, t2);
    g.stu64(obj + 0x60, t3);
    g.stu64(obj + 0x68, t4);
    const uint64_t t5 = g.ldu64(p + 0x20);
    const uint64_t t6 = g.ldu64(p + 0x28);
    const uint64_t t7 = g.ldu64(p + 0x30);
    const uint64_t t8 = g.ldu64(p + 0x38);
    g.stu64(obj + 0x70, t5);
    g.stu64(obj + 0x78, t6);
    g.stu64(obj + 0x80, t7);
    g.stu64(obj + 0x88, t8);
    g.st32(obj + 0x90, 1);
    ret(ctx, 1);
}
