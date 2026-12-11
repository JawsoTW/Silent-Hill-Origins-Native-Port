// 0x275CF8 RegisterTypeEntry(entry): adds a 0x30-byte type entry (its id at +0) to the table at 0x705668 (at most
// 16, count at gp-0x784C) and returns 1. A full table sets error {0x1B7, 0x24A120(1, count)}, an id already in the
// table sets {0x1B7, 0x24A120(0, count)} (both through 0x24A068) and returns 0.
// The game's search is unrolled by four; the values it leaves in a2 / a3 (seen by 0x24A120) are kept.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x275CF8, RegisterTypeEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error records: +0 (duplicate id), +0x10 (table full)
    constexpr uint32_t kTable = 0x705668u, kEntrySize = 0x30u, kErrorCode = 0x1B7u;
    const uint32_t entry = arg(ctx, 0);
    const uint32_t countAt = reg(ctx, 28) - 0x784Cu;
    const int32_t count = static_cast<int32_t>(g.ld32(countAt));

    auto setError = [&](uint32_t at, uint32_t code) {
        const uint32_t record = stackFrame.at(at);
        g.st32(record, kErrorCode);
        setReg(ctx, 4, code);
        setReg(ctx, 5, static_cast<uint32_t>(count));
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, 0);
    };
    if (count >= 16)
        return setError(0x10, 1);

    // the search, with the game's a2 (entry pointer, or the id in the groups of four) and a3 (index)
    uint32_t a2 = kTable, a3 = 0;
    auto duplicate = [&](uint32_t at) { return g.ld32(at) == g.ld32(entry); };
    auto found = [&] {
        setReg(ctx, 6, a2);
        setReg(ctx, 7, a3);
        return setError(0x00, 0);
    };
    if (count > 0)
    {
        const int32_t rest = count & 3;
        // the first count % 4 entries: "a" steps move a2 on, the last ("b") step moves a3 on
        for (int32_t i = 0; i < rest; ++i)
        {
            if (i > 0)
                ++a3;
            const uint32_t at = a2;
            if (i < rest - 1)
            {
                a2 += kEntrySize;
                if (duplicate(at))
                    return found();
            }
            else
            {
                ++a3;
                if (duplicate(at))
                    return found();
            }
        }
        if (rest != 0)
            a2 += kEntrySize;
        // then four at a time
        for (uint32_t group = a2; static_cast<int32_t>(a3) < count; group += 4u * kEntrySize)
        {
            a2 = g.ld32(entry);
            for (uint32_t k = 0; k < 4; ++k)
            {
                if (k == 3)
                    a3 += 4;
                if (g.ld32(group + k * kEntrySize) == a2)
                    return found();
            }
        }
    }
    const uint32_t to = kTable + static_cast<uint32_t>(count) * kEntrySize;
    for (uint32_t o = 0; o < kEntrySize; ++o)
        g.st8(to + o, g.ld8(entry + o));
    g.st32(countAt, static_cast<uint32_t>(count + 1));
    return ret(ctx, 1);
}
