// 0x287168 DestroyEntryArray16(object, offset) (plugin destructor): the object's {count, entries} pair at +offset
// holds 0x10-byte entries {data, kind, n, list}. For each entry: data is freed (and cleared) when set; for kind 3
// each of the n words in list is freed when set; list is freed (and cleared) when set. Then the entry array is
// freed (even when 0) and the pair cleared. All frees go through RwEngineInstance +0x10C. Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287168, DestroyEntryArray16, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFree = 0x7310D4u; // RwEngineInstance +0x10C
    const uint32_t object = arg(ctx, 0), pair = object + arg(ctx, 1);
    auto release = [&](uint32_t p) { call(rdram, ctx, runtime, g.ld32(kFree), {p}); };
    if (g.ld32(pair + 4u) != 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(pair)); ++i)
        {
            const uint32_t entry = g.ld32(pair + 4u) + static_cast<uint32_t>(i) * 0x10u;
            if (g.ld32(entry) != 0)
            {
                release(g.ld32(entry));
                g.st32(entry, 0);
            }
            if (g.ld32(entry + 4u) == 3)
            {
                const uint32_t list = g.ld32(entry + 0xCu);
                for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(entry + 8u)); ++j)
                {
                    const uint32_t p = g.ld32(list + static_cast<uint32_t>(j) * 4u);
                    if (p != 0)
                        release(p);
                }
            }
            if (g.ld32(entry + 0xCu) != 0)
            {
                release(g.ld32(entry + 0xCu));
                g.st32(entry + 0xCu, 0);
            }
        }
        release(g.ld32(pair + 4u));
    }
    g.st32(pair, 0);
    g.st32(pair + 4u, 0);
    return ret(ctx, object);
}
