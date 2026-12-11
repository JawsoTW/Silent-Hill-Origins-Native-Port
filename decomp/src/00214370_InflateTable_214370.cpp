// 0x214370 InflateTable(type, lens, codes, table, bits, work): zlib 1.2.3 inftrees.c inflate_table. Builds the
// decoding table for a set of Huffman code lengths (type 0 the code-length code, 1 literal / lengths, 2
// distances): counts the lengths, picks root = *bits clamped to [min, max], fails (-1) for an over-subscribed or an
// incomplete set (allowed only for one length-1 code outside type 0), sorts the symbols by length into work, then
// fills the root table and the sub-tables it points to (codes are {op, bits, val}; type 1 / 2 take op / val from
// lext / lbase (0x6A6358 / 0x6A6318) or dext / dbase (0x6A63D8 / 0x6A6398)) and the invalid-code entries left
// over. Returns 1 when a literal / length table would pass ENOUGH - MAXD (1456) entries, else 0; *table moves past
// what was used and *bits gets root. The locals are kept in the frame where the game keeps them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x214370, InflateTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = arg(ctx, 0), lens = arg(ctx, 1), codes = arg(ctx, 2), table = arg(ctx, 3);
    const uint32_t bitsAt = arg(ctx, 4), work = arg(ctx, 5);
    const Frame frame(ctx, 0x110);
    const int saves[9][2] = {{20, 0xC0}, {19, 0xD0}, {21, 0xB0}, {16, 0x100}, {17, 0xF0},
                             {18, 0xE0}, {22, 0xA0}, {23, 0x90}, {30, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    constexpr uint32_t kMaxBits = 15, kEnough = 1456;
    const uint32_t here = frame.at(0), count = frame.at(0x10), offs = frame.at(0x30); // this, count[16], offs[16]
    g.st32(frame.at(0x50), type);
    g.st32(frame.at(0x54), lens);
    g.st32(frame.at(0x58), bitsAt);
    const auto countOf = [&](uint32_t len) { return static_cast<uint32_t>(g.ld16(count + len * 2u)); };
    const auto setThis = [&](uint8_t op, uint8_t bits, uint16_t val) {
        g.st8(here, op);
        g.st8(here + 1u, bits);
        g.st16(here + 2u, val);
    };
    const auto put = [&](uint32_t at) { g.stu32(at, g.ldu32(here)); }; // a code, as swl / swr copy it
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
        ret(ctx, v0);
    };

    for (uint32_t len = 0; len <= kMaxBits; ++len)
        g.st16(count + len * 2u, 0u);
    for (uint32_t sym = 0; sym < codes; ++sym)
    {
        const uint32_t at = count + g.ld16(lens + sym * 2u) * 2u;
        g.st16(at, static_cast<uint16_t>(g.ld16(at) + 1u));
    }

    uint32_t root = g.ld32(bitsAt), max = kMaxBits;
    while (max >= 1 && countOf(max) == 0)
        --max;
    if (max < root)
        root = max;
    if (max == 0) // no symbols: a table that makes the decoder report the error
    {
        setThis(64, 1, 0);
        uint32_t next = g.ld32(table);
        put(next);
        g.st32(table, next += 4u);
        put(next);
        g.st32(table, next + 4u);
        g.st32(g.ld32(frame.at(0x58)), 1u);
        return finish(0u);
    }
    uint32_t min = 1;
    while (min < 16u && countOf(min) == 0)
        ++min;
    if (root < min)
        root = min;

    int32_t left = 1;
    for (uint32_t len = 1; len <= kMaxBits; ++len)
    {
        left = left * 2 - static_cast<int32_t>(countOf(len));
        if (left < 0)
            return finish(0xFFFFFFFFu); // over-subscribed
    }
    if (left > 0 && (g.ld32(frame.at(0x50)) == 0 || max != 1))
        return finish(0xFFFFFFFFu); // incomplete

    g.st16(offs + 2u, 0u);
    for (uint32_t len = 1; len < kMaxBits; ++len)
        g.st16(offs + (len + 1u) * 2u, static_cast<uint16_t>(g.ld16(offs + len * 2u) + countOf(len)));
    for (uint32_t sym = 0; sym < codes; ++sym)
    {
        const uint32_t len = g.ld16(lens + sym * 2u);
        if (len != 0)
        {
            const uint32_t at = offs + len * 2u, slot = g.ld16(at);
            g.st16(at, static_cast<uint16_t>(slot + 1u));
            g.st16(work + slot * 2u, static_cast<uint16_t>(sym));
        }
    }

    uint32_t base, extra;
    int32_t end;
    if (type == 0)
        base = extra = work, end = 19;
    else if (type == 1)
        base = 0x6A6318u - 0x202u, extra = 0x6A6358u - 0x202u, end = 256;
    else
        base = 0x6A6398u, extra = 0x6A63D8u, end = -1;
    g.st32(frame.at(0x60), static_cast<uint32_t>(end));

    uint32_t huff = 0, sym = 0, len = min, next = g.ld32(table), curr = root, drop = 0, low = 0xFFFFFFFFu;
    uint32_t used = 1u << (root & 31u);
    const uint32_t mask = used - 1u;
    g.st32(frame.at(0x5C), mask);
    if (type == 1 && !(used < kEnough))
        return finish(1u);
    g.st32(frame.at(0x70), count);

    // the next code of length len, counting in reverse bit order
    const auto stepHuff = [&](uint32_t length) {
        uint32_t incr = 1u << ((length - 1u) & 31u);
        while ((huff & incr) != 0)
            incr >>= 1;
        huff = incr != 0 ? (huff & (incr - 1u)) + incr : 0u;
    };
    for (;;)
    {
        const uint32_t codeBits = len - drop;
        g.st32(frame.at(0x7C), codeBits);
        const uint32_t w = g.ld16(work + sym * 2u);
        g.st8(here + 1u, static_cast<uint8_t>(codeBits));
        if (static_cast<int32_t>(w) < end)
        {
            g.st8(here, 0u);
            g.st16(here + 2u, g.ld16(work + sym * 2u));
        }
        else if (end < static_cast<int32_t>(w))
        {
            g.st8(here, g.ld8(extra + w * 2u));
            g.st16(here + 2u, g.ld16(base + g.ld16(work + sym * 2u) * 2u));
        }
        else // end of block
        {
            g.st16(here + 2u, 0u);
            g.st8(here, 32 + 64);
        }
        g.st32(frame.at(0x78), len * 2u);
        g.st32(frame.at(0x74), len - 1u);
        // replicate it in every entry it matches
        const uint32_t incr = 1u << (codeBits & 31u);
        const uint32_t size = 1u << (curr & 31u);
        uint32_t fill = size;
        do
        {
            fill -= incr;
            put(next + ((huff >> (drop & 31u)) + fill) * 4u);
        } while (fill != 0);
        stepHuff(len);

        ++sym;
        const uint32_t at = count + len * 2u;
        g.st16(at, static_cast<uint16_t>(g.ld16(at) - 1u));
        if (g.ld16(at) == 0)
        {
            if (len == max)
                break;
            len = g.ld16(lens + g.ld16(work + sym * 2u) * 2u);
        }

        if (root < len && (huff & g.ld32(frame.at(0x5C))) != low) // a new sub-table
        {
            if (drop == 0)
                drop = root;
            next += size * 4u;
            curr = len - drop;
            if (curr + drop < max)
            {
                int32_t room = static_cast<int32_t>(1u << (curr & 31u));
                for (;;)
                {
                    room -= static_cast<int32_t>(countOf(curr + drop));
                    if (room <= 0)
                        break;
                    ++curr;
                    room <<= 1;
                    if (!(curr + drop < max))
                        break;
                }
            }
            used += 1u << (curr & 31u);
            if (g.ld32(frame.at(0x50)) == 1 && !(used < kEnough))
                return finish(1u);
            low = huff & g.ld32(frame.at(0x5C));
            const uint32_t entry = g.ld32(table) + low * 4u;
            g.st8(entry, static_cast<uint8_t>(curr));
            g.st8(g.ld32(table) + low * 4u + 1u, static_cast<uint8_t>(root));
            g.st16(g.ld32(table) + low * 4u + 2u,
                   static_cast<uint16_t>(static_cast<int32_t>(next - g.ld32(table)) >> 2));
        }
    }

    // the entries no code reached: invalid-code markers
    g.st8(here, 64);
    g.st8(here + 1u, static_cast<uint8_t>(g.ld32(frame.at(0x7C))));
    g.st16(here + 2u, 0u);
    while (huff != 0)
    {
        if (drop != 0 && (huff & g.ld32(frame.at(0x5C))) != low)
        {
            next = g.ld32(table);
            drop = 0;
            g.st8(here + 1u, static_cast<uint8_t>(root));
            len = root;
        }
        put(next + (huff >> (drop & 31u)) * 4u);
        stepHuff(len);
    }
    g.st32(table, g.ld32(table) + used * 4u);
    g.st32(g.ld32(frame.at(0x58)), root);
    finish(0u);
}
