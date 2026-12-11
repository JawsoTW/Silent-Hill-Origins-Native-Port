// 0x288CA8 ListStreamSize(list): the stream size of a linked list (next at +0x14): 0x1C bytes for each entry plus
// 0x18 for each of its items; an entry's item count is +4, or 0x24A530(entry +0) when that is -1. 0 for no list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x288CA8, ListStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    uint32_t size = 0;
    for (uint32_t entry = arg(ctx, 0); entry != 0; entry = g.ld32(entry + 0x14u))
    {
        uint32_t items = g.ld32(entry + 4u);
        size += 0x10u;
        if (items == 0xFFFFFFFFu)
            items = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(entry)});
        size += items * 0x18u + 0x0Cu;
    }
    return ret(ctx, size);
}
