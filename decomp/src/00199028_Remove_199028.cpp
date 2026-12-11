// 0x199028 Remove_199028(obj, entry): for both slot sets of obj+0xC (+0 then +4, read through GetField0 (0x2AD8A8)),
// when the set is entry+0x24's, entry's index (the half entry+0x20) is below its count (+0x44) and its table (+0x50)
// holds entry there, calls RemoveFromSlotSet (0x2AC838)(set, entry) and counts down 0x338BCC. v0 = 1 when anything
// was removed (0 for no entry).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199028, Remove_199028, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), entry = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    uint32_t removed = 0;
    if (entry == 0)
        return ret(ctx, 0u);
    auto set = [&](uint32_t side) { return call(rdram, ctx, runtime, 0x2AD8A8u, {g.ld32(g.ld32(obj + 0xC) + side)}); };
    for (uint32_t side : {0u, 4u})
    {
        if (set(side) != g.ld32(entry + 0x24))
            continue;
        const uint32_t index = g.ld16(entry + 0x20);
        if (!(index < g.ld32(set(side) + 0x44)))
            continue;
        const uint32_t table = set(side);
        if (g.ld32(g.ld32(table + 0x50) + g.ld16(entry + 0x20) * 4) != entry)
            continue;
        removed = 1;
        call(rdram, ctx, runtime, 0x2AC838u, {set(side), entry});
        g.st32(0x338BCCu, g.ld32(0x338BCCu) - 1);
    }
    ret(ctx, removed);
}
