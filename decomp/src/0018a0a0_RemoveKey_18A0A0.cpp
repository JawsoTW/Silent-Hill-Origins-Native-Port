// 0x18A0A0 RemoveKey_18A0A0(obj, key): finds the node with the key in the list at obj+0x38 {count, head +4, tail +8;
// node {key, next +4, prev +8}}; if there is one, the first node with that same key is unlinked, freed
// (OperatorDelete (0x2022E0)) and the count lowered. Returns the new count, the node when none was unlinked, or 0
// without a match. The key is also left in a word on the stack.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18A0A0, RemoveKey_18A0A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), static_cast<uint32_t>(key));
    uint32_t match = 0;
    for (uint32_t node = g.ld32(obj + 0x3C); node != 0; node = g.ld32(node + 4))
    {
        if (sext(g.ld32(node)) == key)
        {
            match = node;
            break;
        }
    }
    if (match == 0)
        return ret(ctx, 0u);
    const uint32_t list = obj + 0x38;
    uint32_t victim = g.ld32(list + 4), last = match;
    while (victim != 0)
    {
        last = g.ld32(victim);
        if (last == g.ld32(match))
            break;
        victim = g.ld32(victim + 4);
    }
    if (victim == 0)
        return ret(ctx, last);
    const uint32_t prev = g.ld32(victim + 8);
    g.st32(prev == 0 ? list + 4 : prev + 4, g.ld32(victim + 4));
    const uint32_t next = g.ld32(victim + 4);
    g.st32(next == 0 ? list + 8 : next + 8, g.ld32(victim + 8));
    call(rdram, ctx, runtime, 0x2022E0u, {victim});
    const uint32_t count = g.ld32(list) - 1;
    g.st32(list, count);
    ret(ctx, count);
}
