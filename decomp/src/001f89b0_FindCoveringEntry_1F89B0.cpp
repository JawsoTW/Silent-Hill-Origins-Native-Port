// 0x1F89B0 FindCoveringEntry(pc, table, check, resume, done): walks a table of 0x10-byte entries {+0 start, +4 end,
// +8 value, +0xC data} at table+8, ended by a start of -1, for entries with start <= pc - 1 < end (unsigned). With
// resume set, pc is instead an entry of the table: the walk goes on after it (or from it when its start is -1) and
// looks for its end - 1. An entry without data gives its value (the first one found is kept); an entry with data is
// passed to check's function (check +0: fn(check, data, table)), skipped while check has no function or the
// function answers 0, and otherwise ends the walk with *done = 0. *done starts at 1. Returns the first value found.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F89B0, FindCoveringEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pc = arg(ctx, 0), table = arg(ctx, 1), check = arg(ctx, 2), resume = arg(ctx, 3);
    const uint32_t done = static_cast<uint32_t>(reg64(ctx, 8));
    const Frame frame(ctx, 0x80);
    for (int s = 0; s <= 6; ++s)
        st<uint64_t>(rdram, frame.at(0x10u * s), reg64(ctx, 16 + s));
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));

    uint32_t found = 0;
    g.st32(done, 1u);
    if (table == 0)
    {
        ret(ctx, 0u);
        return;
    }
    const uint32_t entries = table + 8u;
    setReg(ctx, 8, entries);
    uint32_t index = 0, key;
    if (resume != 0)
    {
        index = static_cast<uint32_t>(static_cast<int32_t>(pc - entries) >> 4);
        key = g.ld32(pc + 4u) - 1u;
        if (g.ld32(index * 0x10u + entries) != 0xFFFFFFFFu)
            ++index;
    }
    else
        key = pc - 1u;

    for (uint32_t e = index * 0x10u + entries; g.ld32(e) != 0xFFFFFFFFu; e += 0x10u)
    {
        if (key < g.ld32(e) || !(key < g.ld32(e + 4u)))
            continue;
        const uint32_t data = g.ld32(e + 0xCu);
        if (data == 0)
        {
            if (found == 0)
                found = g.ld32(e + 8u);
            continue;
        }
        const uint32_t fn = g.ld32(check);
        if (fn == 0)
            continue;
        if (call(rdram, ctx, runtime, fn, {check, data, table}) == 0)
            continue;
        if (found == 0)
            found = g.ld32(e + 8u);
        g.st32(done, 0u);
        break;
    }
    ret(ctx, found);
}
