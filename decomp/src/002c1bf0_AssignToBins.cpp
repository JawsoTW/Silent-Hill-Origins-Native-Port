// 0x2C1BF0 AssignToBins(obj): spreads the list at obj->+0x28 (next at +0, size: u16 at (node->+8)->+0x28) over 4 bins
// of the capacity at gp-0x7048 (u16): bins at obj+8 = {first node, space left}, in order, moving to the next bin when
// a node doesn't fit. Each node's data gets its order (+0x24) and bin (+0x22); obj->+0x2C = last bin used,
// obj->+0x38 = total size. Returns 0 if they didn't fit in 4 bins, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C1BF0, AssignToBins, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t cap = g.ld16(reg(ctx, 28) - 0x7048u);
    uint32_t node = g.ld32(obj + 0x28);
    for (uint32_t i : {1u, 0u, 7u, 6u, 3u, 2u, 5u, 4u}) // the original's store order
        g.st32(obj + 8 + i * 4, (i & 1) ? cap : 0);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x2C, 0);
    uint32_t ok = 1, bin = 0, order = 0;
    uint32_t item = obj + 8, space = obj + 0xC;
    while (node != 0)
    {
        if (g.ld32(space) < g.ld16(g.ld32(node + 8) + 0x28))
        {
            if (bin >= 3)
                ok = 0;
            else
            {
                ++bin;
                item += 8;
                space += 8;
                g.st32(obj + 0x2C, bin);
            }
        }
        const uint32_t data = g.ld32(node + 8);
        const uint32_t left = g.ld32(space);
        const uint32_t size = g.ld16(data + 0x28);
        g.st32(item, node);
        g.st32(space, left - size);
        g.st16(data + 0x24, static_cast<uint16_t>(order));
        const uint32_t total = g.ld32(obj + 0x38);
        ++order;
        node = g.ld32(node);
        g.st16(data + 0x22, static_cast<uint16_t>(bin));
        g.st32(obj + 0x38, total + size);
    }
    ret(ctx, ok);
}
