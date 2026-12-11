// 0x15A468 TakeLink_15A468(item, owner): when item->+0x18 is set, owner->+0x274 = it and owner->+0x270 = item,
// returning 0; otherwise returns item
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15A468, TakeLink_15A468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t link = g.ld32(item + 0x18);
    if (link != 0)
    {
        g.st32(owner + 0x274, link);
        g.st32(owner + 0x270, item);
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
