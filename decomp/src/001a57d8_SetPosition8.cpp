// 0x1A57D8 SetPosition8(obj, p): copies 8 bytes (any alignment) from p to obj+8, obj+0x18 = 0; v0 = those 8 bytes.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A57D8, SetPosition8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    g.stu64(obj + 8, t1);
    g.st32(obj + 0x18, 0);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
