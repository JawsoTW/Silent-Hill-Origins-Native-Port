// 0x2624A8 LookupEntryForObject(object, out): copies object+0x78 (a record whose key is the halfword at +4) to
// out+0xC, then finds the entry for that key in the object's table (at object + the offset in 0x6B41B4): the
// table's first word is a cached entry pointer, used when its first word equals the key; otherwise the entry
// comes from 0x264E90(table, key). Stores the entry's first word in out+0x10 and returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2624A8, LookupEntryForObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kTableOffset = 0x6B41B4u;
    const uint64_t object = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 1);
    setReg64(ctx, 6, object);
    const uint32_t record = g.ld32(static_cast<uint32_t>(object) + 0x78u);
    g.st32(out + 0xCu, record);
    const uint32_t table = static_cast<uint32_t>(object) + g.ld32(kTableOffset);
    const uint32_t cached = g.ld32(table);
    uint32_t entry;
    if (cached != 0 && g.ld32(cached) == g.ld16(record + 4u))
    {
        entry = table;
    }
    else
    {
        const uint32_t key = g.ld16(g.ld32(out + 0xCu) + 4u);
        call(rdram, ctx, runtime, 0x264E90u, {static_cast<uint32_t>(object) + g.ld32(kTableOffset), key});
        entry = reg(ctx, 2);
    }
    const uint32_t value = g.ld32(entry);
    g.st32(out + 0x10u, value);
    return ret(ctx, value);
}
