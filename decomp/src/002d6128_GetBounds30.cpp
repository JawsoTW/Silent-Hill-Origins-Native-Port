// 0x2D6128 GetBounds30 (obj, out): with inner = obj->+0x40: 0 unless bit 3 of inner->+0x70 is set and inner->+4 is set; then
// copies 16 bytes from inner + 0x30 to out and returns out
#include "decomp_d.h"

PS2X_DECOMP(0x2D6128, GetBounds30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inner = g.ld32(arg(ctx, 0) + 0x40);
    if ((g.ld32(inner + 0x70) & 8u) == 0 || g.ld32(inner + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t out = arg(ctx, 1);
    const uint64_t lo = g.ldu64(inner + 0x30), hi = g.ldu64(inner + 0x38);
    g.stu64(out, lo);
    g.stu64(out + 8, hi);
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
