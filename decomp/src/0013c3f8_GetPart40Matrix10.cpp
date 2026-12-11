// 0x13C3F8 GetPart40Matrix10(obj, p): copies the 64 bytes at +0x10 of obj->+0x40 to p (any alignment); returns
// obj->+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C3F8, GetPart40Matrix10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x10);
    const uint64_t t3 = g.ldu64(t1 + 0x18);
    const uint64_t t4 = g.ldu64(t1 + 0x20);
    const uint64_t t5 = g.ldu64(t1 + 0x28);
    g.stu64(p, t2);
    g.stu64(p + 8, t3);
    g.stu64(p + 0x10, t4);
    g.stu64(p + 0x18, t5);
    const uint64_t t6 = g.ldu64(t1 + 0x30);
    const uint64_t t7 = g.ldu64(t1 + 0x38);
    const uint64_t t8 = g.ldu64(t1 + 0x40);
    const uint64_t t9 = g.ldu64(t1 + 0x48);
    g.stu64(p + 0x20, t6);
    g.stu64(p + 0x28, t7);
    g.stu64(p + 0x30, t8);
    g.stu64(p + 0x38, t9);
    ret(ctx, t1);
}
