// 0x1AB098 FindIndex_1AB098(_, item, key, out): the table at 0x6F81B0 {+4 count, +8 entries (0x30 bytes)}; entry
// item+0x44 (or none when out of range) is searched by 0x1A8198(table, item, entry, key, &found); without a match 0,
// otherwise *out (u16) = the found entry's index, or 0xFFFF when it has none or is out of range, and 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB098, FindIndex_1AB098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x6F81B0u;
    const uint32_t item = arg(ctx, 1), key = arg(ctx, 2), out = arg(ctx, 3);
    Frame f(ctx, 0x40);
    uint64_t q[4];
    std::memcpy(q, &ctx->r[16], 32);
    g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1A8198 sees next to &found
    g.st64(f.at(0x38u), q[1]);
    g.st64(f.at(0x20u), q[2]);
    g.st64(f.at(0x28u), q[3]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t entries = g.ld32(kTable + 8u);
    const uint32_t index = g.ld16(item + 0x44u);
    setReg(ctx, 3, entries);
    uint32_t entry = 0;
    if (entries != 0 && index < g.ld32(kTable + 4u))
    {
        setReg(ctx, 7, index * 0x30u);
        entry = index * 0x30u + entries;
    }
    setReg(ctx, 2, kTable);
    if (entries != 0)
        setReg(ctx, 2, 0x30u);
    if (entry == 0)
    {
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 6, 0);
        setReg(ctx, 8, key);
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x1A8198u, {kTable, item, entry, key, f.at(0)}) == 0)
    {
        setReg(ctx, 3, g.ld32(f.at(0)));
        ret(ctx, 0);
        return;
    }
    const uint32_t found = g.ld32(f.at(0));
    setReg(ctx, 3, found);
    uint32_t v = 0xFFFFu;
    if (found != 0 && g.ld32(kTable + 8u) != 0)
    {
        const uint32_t i = (found - g.ld32(kTable + 8u)) / 0x30u;
        setReg(ctx, 5, i);
        setReg(ctx, 3, 0x30u);
        if (static_cast<int32_t>(i) >= 0 && i < g.ld32(kTable + 4u))
            v = i;
    }
    g.st16(out, static_cast<uint16_t>(v));
    ret(ctx, 1);
}
