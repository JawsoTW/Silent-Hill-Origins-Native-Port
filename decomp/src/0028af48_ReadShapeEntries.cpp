// 0x28AF48 ReadShapeEntries (obj, stream, context): reads obj's entries from stream: a u32 count (0x24D518; not 4 bytes read -> 0) sizes a
// zeroed pointer array (+0xB0/+0xB4: 0x24A160(4, 0x30190), 0x24A378, 0x3124F4), which 0x289C98 turns into the 0x110-byte
// pool; each pooled entry is then read by the callback 0x28BD18(entry, obj, {stream, context}). Without a context the
// stream first holds a table of sub-shapes (0x249EF8 count, an array from the alloc hook 0x7310D0 or an error report via
// 0x24A120 / 0x24A068 and 0; each read by 0x28C4A8, 0 on failure) that the callback gets instead and that is released
// afterwards (0x28D0D0 each, the free hook 0x7310D4). Finally the {entry, key} index (+0xB8) is rebuilt and sorted by
// key like 0x289C98 does, and flag bit 0 (+8) cleared. Returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x28AF48, ReadShapeEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1), context = arg(ctx, 2);
    const uint32_t sp = frame.at(0);
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t countWord = sp + 0x50;
    g.st32(countWord, 0);
    jal(rdram, ctx, runtime, 0x24D518u, {stream, countWord, 4});
    if (reg64(ctx, 2) != 4)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t count = g.ld32(countWord);
    g.st32(obj + 0xB4, count);
    jal(rdram, ctx, runtime, 0x24A160u, {4, 0x30190});
    g.st32(obj + 0xB0, result());
    if (count != 0)
    {
        jal(rdram, ctx, runtime, 0x24A378u, {result(), count, 0x30190});
        jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
        jal(rdram, ctx, runtime, 0x3124F4u, {result(), 0, count * 4});
    }
    const uint32_t flags = g.ld32(obj + 8);
    g.st32(obj + 0xB8, 0);
    g.st32(obj + 0xBC, 0);
    g.st32(obj + 8, flags | 1);
    jal(rdram, ctx, runtime, 0x289C98u, {obj});
    const uint32_t readEntry = 0x28BD18u;
    const auto readAll = [&](uint32_t args) {
        jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
        const uint32_t first = result();
        const uint32_t end = first + g.ld32(obj + 0xB4) * 0x110;
        for (uint32_t e = first; e != end; e += 0x110)
            jal(rdram, ctx, runtime, readEntry, {e, obj, args});
    };
    if (context != 0)
    {
        g.st32(sp, stream);
        g.st32(sp + 4, context);
        readAll(sp);
    }
    else
    {
        // the sub-shape table: {array, count} at sp+0x10, handed over as {stream, &table} at sp+0x20
        const uint32_t table = sp + 0x10, args = sp + 0x20, subCount = sp + 0x54, report = sp + 0x30;
        jal(rdram, ctx, runtime, 0x249EF8u, {stream, subCount, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t n = g.ld32(subCount);
        g.st32(table + 4, n);
        if (n == 0)
            g.st32(table, 0);
        else
        {
            jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {n * 4, 0x30190});
            g.st32(table, result());
            if (result() == 0)
            {
                g.st32(report, 0x190);
                jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(subCount) * 4});
                g.st32(report + 4, result());
                jal(rdram, ctx, runtime, 0x24A068u, {report});
                ret(ctx, 0);
                return;
            }
            for (uint32_t i = 0; i < g.ld32(subCount); ++i)
            {
                jal(rdram, ctx, runtime, 0x28C4A8u, {stream});
                const uint32_t sub = result();
                g.st32(g.ld32(table) + i * 4, sub);
                if (sub == 0)
                {
                    ret(ctx, 0);
                    return;
                }
            }
        }
        g.st32(args + 4, table);
        g.st32(args, stream);
        readAll(args);
        if (g.ld32(table + 4) != 0)
        {
            for (uint32_t i = 0; i < g.ld32(table + 4); ++i)
                jal(rdram, ctx, runtime, 0x28D0D0u, {g.ld32(g.ld32(table) + i * 4)});
            jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10C), {g.ld32(table)});
        }
    }
    // the {entry, key} index, sorted by key
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t pairs = result();
    const uint32_t pairsEnd = pairs + g.ld32(obj + 0xB4) * 8;
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
    uint32_t entry = result();
    for (uint32_t p = pairs; p != pairsEnd; p += 8, entry += 0x110)
        g.st32(p, entry);
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t first = result();
    const uint32_t end = first + g.ld32(obj + 0xB4) * 8;
    if (first != end)
    {
        for (uint32_t p = first; p != end; p += 8)
            g.st32(p + 4, g.ld32(g.ld32(p) + 4));
        const uint32_t last = end - 8, tmp = sp + 0x40;
        for (uint32_t i = first; i < last; i += 8)
            for (uint32_t j = i + 8; j < end; j += 8)
                if (static_cast<int32_t>(g.ld32(j + 4)) < static_cast<int32_t>(g.ld32(i + 4)))
                {
                    g.stu64(tmp, g.ldu64(i));
                    g.stu64(i, g.ldu64(j));
                    g.stu64(j, g.ldu64(tmp));
                }
    }
    g.st32(obj + 8, g.ld32(obj + 8) & ~1u);
    ret(ctx, obj);
}
