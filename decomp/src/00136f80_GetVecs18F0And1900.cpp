// 0x136F80 GetVecs18F0And1900(obj, p, q): copies the 12 bytes at obj+0x18F0 to p and the 12 at obj+0x1900 to q (any
// alignment).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136F80, GetVecs18F0And1900, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const uint64_t t1 = g.ldu64(obj + 0x18F0);
    const uint32_t t2 = g.ld32(obj + 0x18F8);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    const uint64_t t3 = g.ldu64(obj + 0x1900);
    const uint32_t t4 = g.ld32(obj + 0x1908);
    g.stu64(q, t3);
    g.st32(q + 8, t4);
    setReg64(ctx, 2, t3);
    retVoid(ctx);
}
