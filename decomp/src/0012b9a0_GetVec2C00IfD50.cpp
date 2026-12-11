// 0x12B9A0 GetVec2C00IfD50(obj, p): when obj+0xD50 is set, copies the 12 bytes at obj+0x2C00 to p (any alignment).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B9A0, GetVec2C00IfD50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    if (g.ld32(obj + 0xD50) == 0)
        return ret(ctx, 0);
    const uint64_t v = g.ldu64(obj + 0x2C00);
    const uint32_t w = g.ld32(obj + 0x2C08);
    g.stu64(p, v);
    g.st32(p + 8, w);
    setReg64(ctx, 2, v);
    retVoid(ctx);
}
