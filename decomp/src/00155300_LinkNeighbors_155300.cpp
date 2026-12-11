// 0x155300 LinkNeighbors_155300(obj, src): clears the five slot words +0x74..+0x84 (memset 0x3124F4) and the five
// words +0x50, +0x58, +0x60, +0x68, +0x70; when obj->+0x9C is set, fills the slots with MakeSlot_156658
// (0x156658)(obj, node, index): +0x7C from src itself (index 2), +0x78 / +0x74 from the chain through node->+8
// (indexes 1, 0) and +0x80 / +0x84 from the chain through node->+4 (indexes 3, 4). Returns the last result (0 when
// the second chain ran to its end, as the game's register is left).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x155300, LinkNeighbors_155300, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x74, 0, 0x14});
    for (uint32_t k = 0; k < 5; ++k)
        g.st32(obj + 0x70 - k * 8, 0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg(ctx, 4, obj);
    if (g.ld32(obj + 0x9C) == 0)
        return ret(ctx, 0u);
    uint32_t last = call(rdram, ctx, runtime, 0x156658u, {obj, src, 2});
    g.st32(obj + 0x7C, last);
    // the "below" chain: node->+8, slots +0x78 then +0x74
    int32_t index = 1;
    uint32_t slot = obj + 0x78;
    for (uint32_t node = g.ld32(src + 8); node != 0 && index >= 0; node = g.ld32(node + 8), slot -= 4)
    {
        last = call(rdram, ctx, runtime, 0x156658u, {obj, node, static_cast<uint32_t>(index)});
        --index;
        g.st32(slot, last);
    }
    // the "above" chain: node->+4, slots +0x80 then +0x84
    index = 3;
    slot = obj + 0x80;
    for (uint32_t node = g.ld32(src + 4); node != 0; slot += 4)
    {
        last = call(rdram, ctx, runtime, 0x156658u, {obj, node, static_cast<uint32_t>(index)});
        ++index;
        g.st32(slot, last);
        node = g.ld32(node + 4);
        if (node != 0 && index >= 5)
        {
            last = 0; // the slti result
            break;
        }
    }
    ret(ctx, last);
}
