// 0x18F060 FreeLists_18F060(obj): the list at obj+0x9C {count, head +4, tail +8; node {data, next +4, prev +8}}: first
// every node's data is freed along with the block it points to (OperatorDelete (0x2022E0); the pointer is cleared),
// then the nodes are unlinked from the head one by one, freed, and the count lowered until the list is empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18F060, FreeLists_18F060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), list = obj + 0x9C;
    const Frame frame(ctx, 0x40);
    for (uint32_t node = g.ld32(obj + 0xA0); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t data = g.ld32(node);
        if (data == 0)
            continue;
        if (const uint32_t block = g.ld32(data); block != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {block});
            g.st32(data, 0);
        }
        call(rdram, ctx, runtime, 0x2022E0u, {data});
    }
    while (const uint32_t node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 8);
        g.st32(prev == 0 ? list + 4 : prev + 4, g.ld32(node + 4));
        const uint32_t next = g.ld32(node + 4);
        g.st32(next == 0 ? list + 8 : next + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    ret(ctx, 0u);
}
