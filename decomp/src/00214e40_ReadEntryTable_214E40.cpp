// 0x214E40 ReadEntryTable_214E40(obj, a, b): ReadEntryTable_214D00 for the second table: obj+0x34 (header) / +0x38 (0x18-byte entries)
// (ReadSizedBlock_2177B8(a, b, ..)), then builds a lookup table by entry id: the size (+0x40) is the largest of the
// entry count (header +8) and the ids (an id of 0xFFFF counts as 0); a block of size + 1 words (0x202490(.., 2),
// at +0x3C) is cleared ((size * 4) | 1 bytes) and each entry is put at its id (0xFFFF: its own index). +0x30 =
// FindResource_1B44D0(+0x18's +8). Returns what the read returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x214E40, ReadEntryTable_214E40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t base = obj + 0x30u; // {+0 resource, +4 header, +8 entries, +0xC table, +0x10 size}

    const uint32_t result = call(rdram, ctx, runtime, 0x2177B8u, {a, b, obj + 0x34u, obj + 0x38u}); // ReadSizedBlock_2177B8
    const uint32_t header = g.ld32(base + 4u);
    g.st16(base + 0x10u, g.ld16(header + 8u));
    uint32_t entry = g.ld32(base + 8u);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld16(header + 8u)); ++i, entry += 0x18u)
    {
        uint32_t id = g.ld16(entry);
        if (id == 0xFFFFu)
            id = 0;
        const uint32_t size = g.ld16(base + 0x10u);
        g.st16(base + 0x10u, static_cast<uint16_t>(static_cast<int32_t>(id) < static_cast<int32_t>(size) ? size : id));
    }
    const uint32_t table = call(rdram, ctx, runtime, 0x202490u, {(g.ld16(base + 0x10u) + 1u) * 4u, 2u});
    g.st32(base + 0xCu, table);
    call(rdram, ctx, runtime, 0x3124F4u, {table, 0u, (static_cast<uint32_t>(g.ld16(base + 0x10u)) << 2) | 1u}); // memset
    int32_t i = 0;
    if (g.ld16(g.ld32(base + 4u) + 8u) != 0)
    {
        for (; i < static_cast<int32_t>(g.ld16(g.ld32(base + 4u) + 8u)); ++i)
        {
            const uint32_t at = static_cast<uint32_t>(i) * 0x18u + g.ld32(base + 8u);
            uint32_t id = g.ld16(at);
            if (id == 0xFFFFu)
                id = static_cast<uint32_t>(i) & 0xFFFFu;
            g.st32(id * 4u + g.ld32(base + 0xCu), at);
        }
        setReg(ctx, 8, static_cast<uint32_t>(i) * 0x18u);
        setReg(ctx, 9, 0xFFFFu);
    }
    setReg(ctx, 7, static_cast<uint32_t>(i));
    g.st32(base, call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(obj + 0x18u) + 8u})); // FindResource_1B44D0
    ret(ctx, result);
}
