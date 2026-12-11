// 0x2B2C20 SetPosition4C (obj, v): copies the 12-byte vector v (8 unaligned bytes + a word) to obj + 0x4C; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2B2C20, SetPosition4C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x4C, xy);
    g.st32(obj + 0x54, z);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
