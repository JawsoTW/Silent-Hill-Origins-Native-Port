// 0x18A8A8 Clear_18A8A8(table): for each entry in the list table+0x28 {count, head, tail; nodes {data, next, prev}}
// it deletes the data of every node in the entry's own list +0x24 (OperatorDelete (0x2022E0)), empties that list
// (unlink + delete each node), resets its vtable +0x30 = 0x698EA8, empties it again and deletes the entry. Then it
// empties the table's list the same way. v0 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18A8A8, Clear_18A8A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    // unlinks and deletes every node of the list {count, head, tail}, head first
    const auto empty = [&](uint32_t list) {
        while (g.ld32(list + 4) != 0)
        {
            const uint32_t node = g.ld32(list + 4);
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    };
    for (uint32_t node = g.ld32(table + 0x2C); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (entry == 0)
            continue;
        const uint32_t own = entry + 0x24;
        for (uint32_t item = g.ld32(own + 4); item != 0; item = g.ld32(item + 4))
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(item)});
        empty(own);
        g.st32(own + 0xC, 0x698EA8u);
        empty(own);
        call(rdram, ctx, runtime, 0x2022E0u, {entry});
    }
    empty(table + 0x28);
    ret(ctx, 0);
}
