// 0x12B6F0 GetVec2D00(obj, p): copies the 12 bytes (3 floats) at obj+0x2D00 to p (any alignment).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B6F0, GetVec2D00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0x2D00);
    const uint32_t t2 = g.ld32(obj + 0x2D08);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
