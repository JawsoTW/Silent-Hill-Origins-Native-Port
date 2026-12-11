// 0x323BF0 StoreIntoTable (item, owner): owner->+0x1C[item->+0x10] = item->+0x14; returns the slot address
#include "decomp_d.h"

PS2X_DECOMP(0x323BF0, StoreIntoTable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const uint32_t index = g.ld32(item + 0x10), table = g.ld32(arg(ctx, 1) + 0x1C);
    const uint32_t value = g.ld32(item + 0x14);
    const uint32_t slot = (index << 2) + table;
    g.st32(slot, value);
    ret(ctx, slot);
}
