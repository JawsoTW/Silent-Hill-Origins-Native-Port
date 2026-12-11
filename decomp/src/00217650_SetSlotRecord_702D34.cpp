// 0x217650 SetSlotRecord_702D34(i, j): for the set s = *(word at 0x702D34) (none when either is 0): slot i of the
// table at s+0x3C = (records at s+0x38) + j * 0x18. Returns the slot's address, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x217650, SetSlotRecord_702D34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t holder = g.ld32(0x702D34u);
    const uint32_t set = holder != 0 ? g.ld32(holder) : 0u;
    if (set == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t records = g.ld32(set + 0x38u);
    const uint32_t slot = (arg(ctx, 0) << 2) + g.ld32(set + 0x3Cu);
    g.st32(slot, records + arg(ctx, 1) * 0x18u);
    ret(ctx, slot);
}
