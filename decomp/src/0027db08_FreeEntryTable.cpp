// 0x27DB08 FreeEntryTable(table): frees (RwEngineInstance free, 0x730FC8 + 0x10C) the pointer of each of the
// table's count (+0) 8-byte entries (array at +4, pointer in the entry's second word) that is set, then the table
// itself; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27DB08, FreeEntryTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFree = 0x730FC8u + 0x10Cu;
    const uint32_t table = arg(ctx, 0);
    if (g.ld32(table) != 0)
    {
        uint32_t entry = g.ld32(table + 4u) + 4u;
        for (uint32_t i = 0; i < g.ld32(table); ++i, entry += 8u)
        {
            const uint32_t p = g.ld32(entry);
            if (p != 0)
                call(rdram, ctx, runtime, g.ld32(kFree), {p});
        }
    }
    call(rdram, ctx, runtime, g.ld32(kFree), {table});
    return ret(ctx, 0);
}
