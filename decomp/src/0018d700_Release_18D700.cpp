// 0x18D700 Release_18D700(obj, item): drops one use of item (+0x30). When none are left it unlinks item's node from
// the list obj+0xB0 (head +4, tail +8, count +0; node {item, next, prev}) and deletes it, hands item+0x2C's ring
// (+4) to AddOnce_702CF8 (0x2042F0), clears item+0x2C / +0x28, calls the function at 0x73108C(&local, 0x699448,
// item) and Chain1FD040_1FE170 (0x1FE118)(&local), deletes item and, the first time (obj+0xDC clear), calls
// Call1FECD8IfNot701A70 (0x1FF260)(obj, 0x6F8908, 0, 0) and sets obj+0xDC. item is kept in its stack slot (sp+0x40)
// and read back from there like the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18D700, Release_18D700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t slot = frame.at(0x40), local = frame.at(0);
    g.st32(slot, arg(ctx, 1));
    const uint32_t first = g.ld32(slot);
    if (first == 0)
        return retVoid(ctx);
    g.st32(first + 0x30, g.ld32(first + 0x30) - 1);
    const uint32_t item = g.ld32(slot);
    const uint32_t uses = g.ld32(item + 0x30);
    if (uses != 0)
        return ret(ctx, uses);
    const uint32_t list = obj + 0xB0;
    uint32_t node = g.ld32(list + 4);
    while (node != 0 && g.ld32(node) != item)
        node = g.ld32(node + 4);
    if (node != 0)
    {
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
    const uint32_t ring = g.ld32(g.ld32(slot) + 0x2C);
    call(rdram, ctx, runtime, 0x2042F0u, {ring != 0 ? ring + 4 : 0});
    g.st32(g.ld32(slot) + 0x2C, 0);
    g.st32(g.ld32(slot) + 0x28, 0);
    call(rdram, ctx, runtime, g.ld32(0x73108Cu), {local, 0x699448u, g.ld32(slot)});
    call(rdram, ctx, runtime, 0x1FE118u, {local});
    if (g.ld32(slot) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
    const uint32_t done = g.ld32(obj + 0xDC);
    if (done != 0)
        return ret(ctx, done);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8908u, 0, 0});
    g.st32(obj + 0xDC, 1);
    ret(ctx, 1u);
}
