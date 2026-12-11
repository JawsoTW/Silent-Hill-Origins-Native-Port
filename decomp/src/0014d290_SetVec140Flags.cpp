// 0x14D290 SetVec140Flags(obj, p): obj+0x154 = obj+0x150 = 1, then copies the 12 bytes at p to obj+0x140.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D290, SetVec140Flags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    g.st32(obj + 0x154, 1);
    g.st32(obj + 0x150, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint32_t t2 = g.ld32(p + 8);
    g.stu64(obj + 0x140, t1);
    g.st32(obj + 0x148, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
