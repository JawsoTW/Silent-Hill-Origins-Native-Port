// 0x306DD8 BuildGeometryPacket (geo): when geo->+0x34 has bit 4 or 8: marks +0x34 | 0x7FFF0; size = +0x2C->+4 (3 * (size - 2) when bit 2 of
// the word at +0xC is set); fills a 24-byte-per-entry table on the stack with 0x263FC0(geo, size, table, &a, &b, &c); drops the old
// packet (its +0x10 = 0) and gets a new one from the renderer hook (geo->+4)->+4 (geo, holder +0x30, that result, 0x263888); fills the
// packet header at +0x18 (size, +0x18 / +0xC words, a / c / b, data start = header + 0x1EF rounded down to 64, then up to 128 when the
// renderer's +0xB4 byte is set), copies the +0x24 + 10 table entries to +0xA8 and, for each renderer slot (8 bytes from +0x20) whose
// flags & 0x2001 are 1, a pair (data start + 16 * entry word, 4 * slot word); then 0x264600(geo). Always: copies the renderer's +0xB5
// header words (every other one from +0x48 of the packet) to the stack, r = hook (geo->+4)->+8(geo), 0x321B90(data start, record +
// record->+8 + 0xDB); returns r (0 when no packet could be made)
#include "decomp_d.h"

PS2X_DECOMP(0x306DD8, BuildGeometryPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1C0);
    const uint32_t sp = reg(ctx, 29), geo = arg(ctx, 0);
    const uint32_t table = sp, outA = sp + 0x150, outB = sp + 0x154, outC = sp + 0x158, words = sp + 0x120;
    g.st32(outA, 0);
    const uint32_t holder = g.ld32(geo + 0x30), flags = g.ld32(geo + 0x34), renderer = g.ld32(geo + 4);
    g.st32(outB, 0);
    g.st32(outC, 0);
    uint32_t header = g.ld32(holder) + 0x18;
    if ((flags & 0xC) != 0)
    {
        g.st32(geo + 0x34, flags | 0x7FFF0u);
        uint32_t size = g.ld32(g.ld32(geo + 0x2C) + 4);
        if ((g.ld32(g.ld32(geo + 0xC)) & 2) != 0)
            size = (size - 2) * 3;
        setReg(ctx, 8, outB);
        setReg(ctx, 9, outC);
        const uint32_t made = jal(rdram, ctx, runtime, 0x263FC0u, {geo, size, table, outA});

        // replace the packet
        if (g.ld32(holder) != 0)
            g.st32(g.ld32(holder) + 0x10, 0);
        g.st32(holder, 0);
        const uint32_t packet = jal(rdram, ctx, runtime, g.ld32(renderer + 4), {geo, holder, made, 0x263888u});
        g.st32(holder, packet);
        if (packet == 0)
        {
            ret(ctx, 0);
            return;
        }

        // the header
        header = packet + 0x18;
        g.st32(packet + 0x18, 0);
        g.st32(header + 4, 0);
        g.st32(header + 0x10, g.ld32(geo + 0x18));
        const uint32_t mode = g.ld32(g.ld32(geo + 0xC));
        g.st32(geo + 0x38, mode);
        g.st32(header + 0x14, mode);
        g.st32(header + 0xC, size);
        uint32_t i = 0;
        for (; i < g.ld32(geo + 0x24) + 10; i++)
            for (uint32_t k = 0; k < 0x18; k += 8)
                g.stu64(packet + 0xA8 + i * 0x18 + k, g.ldu64(table + i * 0x18 + k));
        setReg(ctx, 7, i);
        g.st32(header + 0x18, g.ld32(outA));
        g.st32(header + 0x1C, g.ld32(outC));
        g.st32(header + 0x2C, 1);
        g.st32(header + 0x20, g.ld32(outB));
        g.st32(header + 0x24, 0);
        g.st32(header + 0x28, 0);
        uint32_t data = (header + 0x1EF) & ~0x3Fu;
        if (g.ld8(renderer + 0xB4) != 0)
            data = (data + 0x7F) & ~0x7Fu;
        g.st32(header + 8, data);

        // a (data, size) pair for each slot the renderer uses
        uint32_t pair = header + 0x34, s = 0;
        for (; s < g.ld32(geo + 0x24) + 10; s++)
        {
            const uint32_t slot = renderer + 0x20 + s * 8;
            if ((g.ld32(slot) & 0x2001) != 1)
                continue;
            const uint32_t entry = header + 0x98 + s * 0x18;
            const uint32_t at = g.ld32(geo + 0x24) == 0 ? g.ld32(entry) : g.ld32(entry + 4);
            g.st32(pair - 4, g.ld32(header + 8) + at * 16);
            g.st32(pair, g.ld32(slot + 4) * 4);
            pair += 8;
        }
        if (s != 0) // the loop's registers are left for 0x264600
        {
            setReg(ctx, 5, pair);
            setReg(ctx, 6, renderer + 0x20 + s * 8);
            setReg(ctx, 7, s);
            setReg(ctx, 8, header + 0x9C + s * 0x18);
            setReg(ctx, 9, 1);
        }
        jal(rdram, ctx, runtime, 0x264600u, {geo});
    }

    // the header words for the draw hook
    const uint32_t count = g.ld8(renderer + 0xB5);
    setReg(ctx, 5, words);
    setReg(ctx, 6, count);
    setReg(ctx, 7, 0);
    if (count != 0)
    {
        for (uint32_t i = 0; i < count; i++)
            g.st32(words + i * 4, g.ld32(header + 0x30 + i * 8));
        setReg(ctx, 7, count);
        setReg(ctx, 8, words + count * 4);
    }
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(renderer + 8), {geo});
    const uint32_t record = g.ld32(g.ld32(geo + 0x30));
    jal(rdram, ctx, runtime, 0x321B90u, {g.ld32(header + 8), g.ld32(record + 8) + record + 0xDB});
    ret(ctx, r);
}
