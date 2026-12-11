// 0x14EE08 GetPositionAndW_14EE08(obj, out): a method (vtable 0x691F44; funcs2 starts it 10 words early at 0x14EDE0,
// dead tails): out = the vector +0x7C with +0x94 as its 4th word. Leaves +0x94 in f0 as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14EE08, GetPositionAndW_14EE08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t first = g.ldu64(obj + 0x7C);
    const uint32_t last = g.ld32(obj + 0x84);
    g.stu64(out, first);
    g.st32(out + 8, last);
    setReg64(ctx, 2, first);
    setReg(ctx, 3, last);
    ctx->f[0] = g.ldf(obj + 0x94);
    g.stf(out + 0xC, ctx->f[0]);
    retVoid(ctx);
}
