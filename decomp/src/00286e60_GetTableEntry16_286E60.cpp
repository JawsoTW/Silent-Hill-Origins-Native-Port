// 0x286E60 GetTableEntry16_286E60(base, i): with t = base + the offset held at gp-0x775C: the address of 16-byte
// entry i of the array at t+4 when i < the count t+0 (signed), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x286E60, GetTableEntry16_286E60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t t = arg(ctx, 0) + g.ld32(gp - 0x775C);
    if (!(static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(sext(g.ld32(t)))))
        return ret(ctx, 0);
    ret(ctx, g.ld32(t + 4) + (arg(ctx, 1) << 4));
}
