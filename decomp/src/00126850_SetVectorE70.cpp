// 0x126850 SetVectorE70(obj, p): copies 12 bytes (any alignment) from p to obj+0xE70, obj+0xE60 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126850, SetVectorE70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint32_t t2 = g.ld32(p + 8);
    g.stu64(obj + 0xE70, t1);
    g.st32(obj + 0xE78, t2);
    g.st32(obj + 0xE60, 1);
    ret(ctx, 1);
}
