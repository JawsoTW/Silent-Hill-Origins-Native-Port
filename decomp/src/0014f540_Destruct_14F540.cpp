// 0x14F540 Destruct_14F540(obj, flags): +4 = 0x692268; obj leaves the messages 0x6BF890, 0x6BF888, 0x6F8880,
// 0x6BEFB8, 0x6B44C8 and 0x6BF8D0 (func_1FEC30 (0x1FEC30)), the handles 0x6BEFB8..0x6BEFC8 are reset (func_1FEB08
// (0x1FEB08)) and func_14F418 (0x14F418)(obj) runs; the two lists +8 and +0x10 (count at +0xC / +0x14, nodes linked
// by
// +0x180 next and +0x184 back) are emptied from the head, each node unlinked and freed (func_14EF18 (0x14EF18)(node,
// 2),
// func_2022E0 (0x2022E0)); +0x18 = +0x1C = 0, whatever is still on the lists is freed too, and func_1FF188
// (0x1FF188)(obj,
// flags) finishes
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F540, Destruct_14F540, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t lists = obj + 8;
    g.st32(obj + 4, 0x692268u);
    for (const uint32_t m : {0x6BF890u, 0x6BF888u, 0x6F8880u, 0x6BEFB8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, m});
    for (const uint32_t h : {0x6BEFB8u, 0x6BEFC0u, 0x6BEFC8u})
        call(rdram, ctx, runtime, 0x1FEB08u, {h});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6B44C8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6BF8D0u});
    call(rdram, ctx, runtime, 0x14F418u, {obj});
    auto freeNode = [&](uint32_t node)
    {
        if (node == 0)
            return;
        call(rdram, ctx, runtime, 0x14EF18u, {node, 2});
        call(rdram, ctx, runtime, 0x2022E0u, {node});
    };
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t head = lists + 8 * k, count = head + 4;
        for (uint32_t node = g.ld32(head); node != 0; node = g.ld32(head))
        {
            const uint32_t back = g.ld32(node + 0x184);
            if (back != 0)
                g.st32(back + 0x180, g.ld32(node + 0x180));
            const uint32_t next = g.ld32(node + 0x180);
            if (next != 0)
                g.st32(next + 0x184, g.ld32(node + 0x184));
            if (g.ld32(head) == node)
                g.st32(head, g.ld32(node + 0x180));
            g.st32(count, g.ld32(count) - 1);
            freeNode(node);
        }
    }
    uint32_t rest = g.ld32(lists + 8);
    g.st32(lists + 0x10, 0);
    g.st32(lists + 0x14, 0);
    while (rest != 0)
    {
        const uint32_t node = rest;
        rest = g.ld32(rest + 0x180);
        freeNode(node);
    }
    rest = g.ld32(lists);
    while (rest != 0)
    {
        const uint32_t node = rest;
        rest = g.ld32(rest + 0x180);
        freeNode(node);
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {obj, flags})), retVoid(ctx));
}
