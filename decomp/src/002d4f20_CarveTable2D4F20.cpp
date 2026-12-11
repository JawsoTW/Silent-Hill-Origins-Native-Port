// 0x2D4F20 CarveTable2D4F20 (arena, count): carves a hash table out of the bump arena (arena +8 the next free byte, kept 16-byte aligned): a
// header (+0 buckets, +4 bucket count, +8 count, +0xC entries) and count 0x28-byte entries after it, cleared with
// 0x2B4A40 (memset); then the buckets, a power of two above count / 2 (1 when count < 2), cleared by 0x2B4A40 and
// again word by word. Returns the header
#include "decomp_d.h"

PS2X_DECOMP(0x2D4F20, CarveTable2D4F20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), count = arg(ctx, 1);
    const uint32_t next = arena + 8, entryBytes = count * 0x28;
    auto align16 = [](uint32_t a) { return (a + 0xF) & 0xFFFFFFF0u; };
    const uint32_t header = align16(g.ld32(next));
    const uint32_t entries = align16((header + 0x1F) & 0xFFFFFFF0u);
    g.st32(next, entries);
    g.st32(header + 0xC, entries);
    jal(rdram, ctx, runtime, 0x2B4A40u, {entries, 0, entryBytes});
    g.st32(header + 8, count);
    g.st32(header + 4, 1);
    g.st32(next, align16(g.ld32(next) + entryBytes));
    uint32_t half = count >> 1;
    if (half != 0)
    {
        uint32_t buckets = 1;
        do
        {
            half >>= 1;
            buckets <<= 1;
        } while (half != 0);
        g.st32(header + 4, buckets);
    }
    const uint32_t table = align16(g.ld32(next));
    g.st32(next, table);
    g.st32(header + 0, table);
    jal(rdram, ctx, runtime, 0x2B4A40u, {table, 0, g.ld32(header + 4) << 2});
    const uint32_t buckets = g.ld32(header + 4);
    g.st32(next, align16(g.ld32(next) + (buckets << 2)));
    const uint32_t at = g.ld32(header + 0);
    for (uint32_t i = 0; i < buckets; ++i)
        g.st32(at + 4 * i, 0);
    ret(ctx, header);
}
