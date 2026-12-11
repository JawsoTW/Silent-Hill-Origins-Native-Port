// 0x18EEE0 LoadNames_18EEE0(obj, name): finds the group named by the word 0x338AE4 under FindOrCreate_6B4144
// (0x1F48D0) and name under it (FindOrAddByName (0x1F4F58)(parent, name, 1 / 0)). For each of its kind-2 entries
// 0x699480 (Call1F5340Kind2 (0x1F4D48) gives the count, Call1F53D0Kind7 (0x1F4E48)(group, i, &text) each text) it
// makes an {copy, hash} pair (0x2023C0 (8, 2); the copy sized by the function at 0x7310BC + 1, 0x202490, filled by
// TerminateThenHook731098 (0x206E68); IdHash (0x197100)(copy, -1)) and appends it in a new 12-byte node (0x202160)
// to the list obj+0x9C (count +0, head +4, tail +8). v0 = the new count (0 when nothing was found).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18EEE0, LoadNames_18EEE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
    const uint32_t parent = call(rdram, ctx, runtime, 0x1F4F58u, {root, g.ld32(0x338AE4u), 1});
    if (parent == 0)
        return ret(ctx, 0u);
    setReg(ctx, 4, parent);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0);
    const uint32_t group = call(rdram, ctx, runtime, 0x1F4F58u);
    if (group == 0)
        return ret(ctx, 0u);
    const uint32_t countSlot = frame.at(0), textSlot = frame.at(4), list = obj + 0x9C;
    g.st32(countSlot, 0);
    call(rdram, ctx, runtime, 0x1F4D48u, {group, 0x699480u, countSlot});
    if (g.ld32(countSlot) == 0)
        return retVoid(ctx);
    uint32_t i = 0, total;
    do
    {
        g.st32(textSlot, 0);
        call(rdram, ctx, runtime, 0x1F4E48u, {group, i, textSlot});
        const uint32_t pair = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
        const uint32_t text = g.ld32(textSlot);
        const uint32_t size = call(rdram, ctx, runtime, g.ld32(0x73108Cu + 0x30), {text}) + 1;
        const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        g.st32(pair, copy);
        call(rdram, ctx, runtime, 0x206E68u, {copy, text, size});
        g.st32(pair + 4, call(rdram, ctx, runtime, 0x197100u, {g.ld32(pair), 0xFFFFFFFFu}));
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
        g.st32(node, pair);
        const uint32_t tail = g.ld32(list + 8);
        g.st32(node + 4, 0);
        g.st32(node + 8, tail);
        if (g.ld32(list + 8) != 0)
            g.st32(g.ld32(list + 8) + 4, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        g.st32(list + 8, node);
        ++i;
        total = g.ld32(obj + 0x9C) + 1;
        const uint32_t count = g.ld32(countSlot);
        g.st32(obj + 0x9C, total);
        if (!(i < count))
            break;
    } while (true);
    ret(ctx, total);
}
