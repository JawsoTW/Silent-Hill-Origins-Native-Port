// 0x14F418 ClearLists_14F418(obj): both lists (head and count at +8/+0xC and +0x10/+0x14, nodes linked through
// +0x180 next and +0x184 previous) are emptied from the head: each node is unlinked, func_14EF18 (0x14EF18)(node, 2)
// and
// func_2022E0 (0x2022E0)(node); then +0x18 and +0x1C = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F418, ClearLists_14F418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const auto clear = [&](uint32_t list)
    {
        for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(list))
        {
            const uint32_t prev = g.ld32(node + 0x184);
            if (prev != 0)
                g.st32(prev + 0x180, g.ld32(node + 0x180));
            const uint32_t next = g.ld32(node + 0x180);
            if (next != 0)
                g.st32(next + 0x184, g.ld32(node + 0x184));
            if (g.ld32(list) == node)
                g.st32(list, g.ld32(node + 0x180));
            g.st32(list + 4, g.ld32(list + 4) - 1);
            call(rdram, ctx, runtime, 0x14EF18u, {node, 2});
            call(rdram, ctx, runtime, 0x2022E0u, {node});
        }
    };
    clear(obj + 8);
    clear(obj + 0x10);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    retVoid(ctx);
}
