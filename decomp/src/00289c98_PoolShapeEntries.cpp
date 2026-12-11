// 0x289C98 PoolShapeEntries (obj): when obj's flag bit 0 (+8) is set, moves its entries (the array behind +0xB0, +0xB4 of them) into a pool
// of 0x110-byte copies (0x24A160(0x110, 0x301A3); each copy from 0x24A270 is filled by 0x289668 and the original released
// by 0x289698), frees the old array (0x24A4C8), clears the flag and builds an index of 8-byte {copy, key} pairs (+0xB8,
// 0x24A160(8, 0x30190) / 0x24A378), key = the copy's +4, sorted by key (lowest first, a plain selection sort; the game's
// loops are unrolled by 4). +0xBC = 0 when there were entries. Returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x289C98, PoolShapeEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t obj = arg(ctx, 0);
    if (!(g.ld32(obj + 8) & 1))
    {
        ret(ctx, obj);
        return;
    }
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    jal(rdram, ctx, runtime, 0x24A160u, {0x110, 0x301A3});
    const uint32_t pool = result();
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
    const uint32_t entries = result();
    const uint32_t entriesEnd = entries + g.ld32(obj + 0xB4) * 4;
    for (uint32_t p = entries; p != entriesEnd; p += 4)
    {
        jal(rdram, ctx, runtime, 0x24A270u, {pool, 0x301A3});
        const uint32_t copy = result();
        const uint32_t original = g.ld32(p);
        setReg(ctx, 5, original); // a1 keeps it (0) when there is nothing to copy
        if (original != 0)
        {
            jal(rdram, ctx, runtime, 0x289668u, {copy, original});
            jal(rdram, ctx, runtime, 0x289698u, {g.ld32(p)});
        }
    }
    jal(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(obj + 0xB0)});
    const uint32_t flags = g.ld32(obj + 8);
    g.st32(obj + 0xB0, pool);
    g.st32(obj + 8, flags & ~1u);
    jal(rdram, ctx, runtime, 0x24A160u, {8, 0x30190});
    const uint32_t count = g.ld32(obj + 0xB4);
    g.st32(obj + 0xB8, result());
    if (count == 0)
    {
        ret(ctx, obj);
        return;
    }
    jal(rdram, ctx, runtime, 0x24A378u, {result(), count, 0x30190});
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t pairs = result();
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
    uint32_t copy = result();
    const uint32_t pairsEnd = pairs + g.ld32(obj + 0xB4) * 8;
    for (uint32_t p = pairs; p != pairsEnd; p += 8, copy += 0x110)
        g.st32(p, copy);
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t first = result();
    const uint32_t end = first + g.ld32(obj + 0xB4) * 8;
    if (first != end)
    {
        for (uint32_t p = first; p != end; p += 8)
            g.st32(p + 4, g.ld32(g.ld32(p) + 4));
        const uint32_t last = end - 8, tmp = frame.at(0);
        for (uint32_t i = first; i < last; i += 8)
            for (uint32_t j = i + 8; j < end; j += 8)
                if (static_cast<int32_t>(g.ld32(j + 4)) < static_cast<int32_t>(g.ld32(i + 4)))
                {
                    g.stu64(tmp, g.ldu64(i));
                    g.stu64(i, g.ldu64(j));
                    g.stu64(j, g.ldu64(tmp));
                }
    }
    g.st32(obj + 0xBC, 0);
    ret(ctx, obj);
}
