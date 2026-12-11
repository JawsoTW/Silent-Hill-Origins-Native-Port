// 0x13D4D8 LinkOrReturn_13D4D8(item, box): when item->+0x18 is set, box->+0x188 = it, box->+0x184 = item
// and returns 0; else returns item
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D4D8, LinkOrReturn_13D4D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t item = reg64(ctx, 4);
    const uint32_t box = arg(ctx, 1);
    const uint32_t next = g.ld32(static_cast<uint32_t>(item) + 0x18);
    if (next != 0)
    {
        g.st32(box + 0x188, next);
        g.st32(box + 0x184, static_cast<uint32_t>(item));
        setReg64(ctx, 2, 0);
    }
    else
    {
        setReg64(ctx, 2, item);
    }
    retVoid(ctx);
}
