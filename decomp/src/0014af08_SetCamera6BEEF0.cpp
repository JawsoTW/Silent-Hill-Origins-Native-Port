// 0x14AF08 SetCamera6BEEF0(obj): copies 64 bytes from p to 0x6BEEF0, sets 0x6BEF30 = 1 and 0x3384D8 = 0 (v0 keeps the
// upper half of an address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14AF08, SetCamera6BEEF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t t1 = g.ldu64(obj);
    const uint64_t t2 = g.ldu64(obj + 8);
    const uint64_t t3 = g.ldu64(obj + 0x10);
    g.stu64(0x6BEEF0u, t1);
    g.stu64(0x6BEEF8u, t2);
    g.stu64(0x6BEF00u, t3);
    const uint64_t t4 = g.ldu64(obj + 0x18);
    const uint64_t t5 = g.ldu64(obj + 0x20);
    const uint64_t t6 = g.ldu64(obj + 0x28);
    g.stu64(0x6BEF08u, t4);
    g.stu64(0x6BEF10u, t5);
    g.stu64(0x6BEF18u, t6);
    const uint64_t t7 = g.ldu64(obj + 0x30);
    const uint64_t t8 = g.ldu64(obj + 0x38);
    g.stu64(0x6BEF20u, t7);
    g.stu64(0x6BEF28u, t8);
    g.st32(0x6BEF30u, 1);
    g.st32(0x3384D8u, 0);
    ret(ctx, 0x6C0000u);
}
