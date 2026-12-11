// 0x212848 Inflate(strm, flush): zlib 1.2.3 inflate.c inflate(), built with 64-bit longs (hold, check, totals and
// the gzip header time are 64-bit). The usual state machine over HEAD .. SYNC (jump table 0x6A6290): zlib / gzip
// headers (crc32 0x222738, adler32 0x221F50, gzip header fields into state->head), stored blocks (zmemcpy
// 0x1D7F70), fixed tables (0x6A5800 / 0x6A6000) or dynamic ones built with inflate_table 0x214370 (order 0x6A6080),
// lengths / distances decoded by hand or by inflate_fast 0x222768 when there is room, the check and length
// trailers. On leaving it saves the stream, updates the window (updatewindow 0x2126F0; -4 when that fails), the
// totals and the running check, sets data_type and turns Z_OK into Z_BUF_ERROR when nothing moved or Z_FINISH was
// asked. The locals are kept in the frame where the game keeps them ({op, bits, val} codes at sp / sp+0x10, header
// bytes at sp+0x20, flush, put, left, in, out, ret), and a2-t3 are mirrored as the game leaves them, since the
// calls see them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212848, Inflate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t strm64 = reg64(ctx, 4);
    const uint32_t strm = static_cast<uint32_t>(strm64);
    const Frame frame(ctx, 0x110);
    const auto F = [&](uint32_t off) { return frame.at(off); };
    const int saves[10][2] = {{23, 0x90}, {16, 0x100}, {17, 0xF0}, {18, 0xE0}, {19, 0xD0},
                              {20, 0xC0}, {21, 0xB0}, {22, 0xA0}, {30, 0x80}, {31, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, F(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, F(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const uint32_t HERE = F(0), LAST = F(0x10), HBUF = F(0x20), FLUSH = F(0x30), PUT = F(0x34), LEFT = F(0x38);
    const uint32_t IN = F(0x40), OUT = F(0x50), RET = F(0x60);
    constexpr uint32_t kCrc32 = 0x222738u, kAdler32 = 0x221F50u, kMemCopy = 0x1D7F70u, kInflateTable = 0x214370u;
    constexpr uint32_t kOrder = 0x6A6080u;
    enum : uint32_t { HEAD, FLAGS, TIME, OS, EXLEN, EXTRA, NAME, COMMENT, HCRC, DICTID, DICT, TYPE, TYPEDO, STORED,
                      COPY, TABLE, LENLENS, CODELENS, LEN, LENEXT, DIST, DISTEXT, MATCH, LIT, CHECK, LENGTH, DONE,
                      BAD, MEM, SYNC };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    reload();

    g.st32(FLUSH, arg(ctx, 1));
    if (strm64 == 0)
        return finish(0xFFFFFFFEu); // Z_STREAM_ERROR
    const uint32_t st = g.ld32(strm + 0x24u);
    if (st == 0 || g.ld32(strm + 0x10u) == 0 || (g.ld32(strm) == 0 && g.ld32(strm + 4u) != 0))
        return finish(0xFFFFFFFEu);
    if (g.ld32(st) == TYPE)
        g.st32(st, TYPEDO); // skip the check
    // LOAD
    g.st32(LEFT, g.ld32(strm + 0x14u));
    g.st32(PUT, g.ld32(strm + 0x10u));
    uint32_t next = g.ld32(strm), have = g.ld32(strm + 4u);
    uint64_t hold = g.ld64(st + 0x40u);
    uint32_t bits = g.ld32(st + 0x48u);
    g.st32(IN, have);
    g.st32(OUT, g.ld32(LEFT));
    g.st32(RET, 0u);

    // state fields
    const auto mode = [&]() { return g.ld32(st); };
    const auto setMode = [&](uint32_t m) { g.st32(st, m); };
    const auto flags = [&]() { return g.ld32(st + 0x10u); };
    const auto head = [&]() { return g.ld32(st + 0x28u); };
    const auto check = [&]() { return g.ld64(st + 0x18u); };
    const auto setCheck = [&](uint64_t v) { g.st64(st + 0x18u, v); };
    const auto length = [&]() { return g.ld32(st + 0x4Cu); };
    const auto setLength = [&](uint32_t v) { g.st32(st + 0x4Cu, v); };
    const auto put = [&]() { return g.ld32(PUT); };
    const auto left = [&]() { return g.ld32(LEFT); };
    const auto bad = [&](uint32_t msg) {
        g.st32(strm + 0x20u, msg);
        setMode(BAD);
    };
    // PULLBYTE: putEachTime is the game's "lw a2, put" in the branch delay slot (else only when leaving)
    const auto pull = [&](bool putEachTime) {
        if (putEachTime || have == 0)
            a2 = sext(put());
        if (have == 0)
            return false;
        hold += static_cast<uint64_t>(g.ld8(next)) << (bits & 63u);
        --have;
        ++next;
        bits += 8;
        return true;
    };
    const auto needBits = [&](uint32_t n) {
        while (bits < n)
            if (!pull(true))
                return false;
        return true;
    };
    const auto dropBits = [&](uint32_t n) {
        hold >>= n & 63u;
        bits -= n;
    };
    const auto low32 = [&]() { return static_cast<uint32_t>(hold); }; // the (int) the game masks
    const auto crcBytes = [&](uint32_t n) { // CRC2 / CRC4 over the header bytes of hold
        for (uint32_t k = 0; k < n; ++k)
            g.st8(HBUF + k, static_cast<uint8_t>(hold >> (8 * k)));
        a1 = sext(HBUF);
        a2 = n;
        a0 = check();
        setCheck(callAt(kCrc32));
    };
    const auto reverse = [](uint64_t q) {
        return ((q >> 24) & 0xFFu) + ((q >> 8) & 0xFF00u) + ((q & 0xFF00u) << 8) + ((q & 0xFFu) << 24);
    };
    // a code {op, bits, val} from table at index, as lwl / lwr read it; the word goes to HERE
    const auto fetch = [&](uint32_t table, uint32_t index) {
        const uint32_t word = g.ldu32(table + index * 4u);
        g.stu32(HERE, word);
        return word;
    };
    const auto hereOp = [&]() { return static_cast<uint32_t>(g.ld8(HERE)); };
    const auto hereBits = [&]() { return static_cast<uint32_t>(g.ld8(HERE + 1u)); };
    const auto hereVal = [&]() { return static_cast<uint32_t>(g.ld16(HERE + 2u)); };
    const auto lowBits = [&](uint32_t n) { // BITS(n) as the game masks it: (int)hold & ((1 << n) - 1)
        return static_cast<uint32_t>(hold) & ((1u << (n & 31u)) - 1u);
    };

    for (;;)
    {
        const uint32_t m = mode();
        if (m >= 30)
            return finish(0xFFFFFFFEu);
        switch (m)
        {
        case HEAD:
            if (g.ld32(st + 8u) == 0) // wrap
            {
                setMode(TYPEDO);
                break;
            }
            if (!needBits(16))
                goto leave;
            if ((g.ld32(st + 8u) & 2u) != 0 && hold == 0x8B1Fu) // gzip header
            {
                a0 = 0;
                a1 = 0;
                a2 = 0;
                setCheck(callAt(kCrc32));
                g.st8(HBUF, 0x1Fu);
                g.st8(HBUF + 1u, 0x8Bu);
                a1 = sext(HBUF);
                a2 = 2;
                a0 = check();
                setCheck(callAt(kCrc32));
                hold = 0;
                bits = 0;
                setMode(FLAGS);
                break;
            }
            g.st32(st + 0x10u, 0u); // flags: no header
            if (head() != 0)
                g.st32(head() + 0x38u, 0xFFFFFFFFu); // done = -1
            if ((g.ld32(st + 8u) & 1u) == 0)
            {
                bad(0x6A60A8u); // incorrect header check
                break;
            }
            {
                const uint32_t s0 = low32();
                a0 = (static_cast<uint64_t>(s0 & 0xFFu) << 8) + (hold >> 8);
                a1 = 31;
                if (callAt(0x3299C8u) != 0) // __umoddi3
                {
                    bad(0x6A60A8u);
                    break;
                }
                if ((s0 & 0xFu) != 8) // Z_DEFLATED
                {
                    bad(0x6A60C0u); // unknown compression method
                    break;
                }
                hold >>= 4;
                const uint32_t len = (low32() & 0xFu) + 8u;
                bits -= 4;
                if (g.ld32(st + 0x2Cu) < len) // wbits
                {
                    bad(0x6A60E0u); // invalid window size
                    break;
                }
                g.st32(st + 0x14u, 1u << (len & 31u)); // dmax
                a0 = 0;
                a1 = 0;
                a2 = 0;
                const uint64_t adler = callAt(kAdler32);
                setCheck(adler);
                g.st64(strm + 0x38u, adler);
                setMode((hold & 0x200u) != 0 ? DICTID : TYPE);
                hold = 0;
                bits = 0;
            }
            break;

        case FLAGS:
            if (!needBits(16))
                goto leave;
            g.st32(st + 0x10u, low32());
            if ((low32() & 0xFFu) != 8)
            {
                bad(0x6A60C0u); // unknown compression method
                break;
            }
            if ((low32() & 0xE000u) != 0)
            {
                bad(0x6A60F8u); // unknown header flags set
                break;
            }
            if (head() != 0)
                g.st32(head(), static_cast<uint32_t>((hold >> 8) & 1u)); // text
            if ((flags() & 0x200u) != 0)
                crcBytes(2);
            hold = 0;
            bits = 0;
            setMode(TIME);
            [[fallthrough]];
        case TIME:
            if (!needBits(32))
                goto leave;
            if (head() != 0)
                g.st64(head() + 8u, hold); // time
            a3 = hold >> 24;
            if ((flags() & 0x200u) != 0)
            {
                a3 &= 0xFFu;
                crcBytes(4);
            }
            hold = 0;
            bits = 0;
            setMode(OS);
            [[fallthrough]];
        case OS:
            if (!needBits(16))
                goto leave;
            if (head() != 0)
            {
                g.st32(head() + 0x10u, low32() & 0xFFu);                    // xflags
                g.st32(head() + 0x14u, static_cast<uint32_t>(hold >> 8)); // os
            }
            if ((flags() & 0x200u) != 0)
                crcBytes(2);
            hold = 0;
            bits = 0;
            setMode(EXLEN);
            [[fallthrough]];
        case EXLEN:
            if ((flags() & 0x400u) != 0)
            {
                if (!needBits(16))
                    goto leave;
                setLength(low32());
                if (head() != 0)
                    g.st32(head() + 0x1Cu, low32()); // extra_len
                if ((flags() & 0x200u) != 0)
                    crcBytes(2);
                hold = 0;
                bits = 0;
            }
            else if (head() != 0)
                g.st32(head() + 0x18u, 0u); // extra = Z_NULL
            setMode(EXTRA);
            [[fallthrough]];
        case EXTRA:
            if ((flags() & 0x400u) != 0)
            {
                uint32_t copy = length();
                if (have < copy)
                    copy = have;
                if (copy != 0)
                {
                    if (head() != 0)
                    {
                        a3 = sext(g.ld32(head() + 0x18u));
                        if (static_cast<uint32_t>(a3) != 0)
                        {
                            const uint32_t len = g.ld32(head() + 0x1Cu) - length(), max = g.ld32(head() + 0x20u);
                            a1 = sext(next);
                            a0 = sext(static_cast<uint32_t>(a3) + len);
                            a2 = sext(max < len + copy ? max - len : copy);
                            callAt(kMemCopy);
                        }
                    }
                    if ((flags() & 0x200u) != 0)
                    {
                        a1 = sext(next);
                        a0 = check();
                        a2 = sext(copy);
                        setCheck(callAt(kCrc32));
                    }
                    have -= copy;
                    next += copy;
                    setLength(length() - copy);
                }
                if (length() != 0)
                    goto leave;
            }
            setLength(0u);
            setMode(NAME);
            [[fallthrough]];
        case NAME:
        case COMMENT:
        {
            const bool name = mode() == NAME;
            const uint32_t flag = name ? 0x800u : 0x1000u, field = name ? 0x24u : 0x2Cu;
            if ((flags() & flag) != 0)
            {
                if (have == 0)
                    goto leave;
                uint32_t copy = 0, len;
                do
                {
                    len = g.ld8(next + copy);
                    ++copy;
                    const uint32_t h = head();
                    if (h != 0)
                    {
                        const uint32_t buffer = g.ld32(h + field);
                        if (buffer != 0 && length() < g.ld32(h + field + 4u)) // name_max / comm_max
                        {
                            g.st8(buffer + length(), static_cast<uint8_t>(len));
                            setLength(length() + 1u);
                        }
                    }
                } while (len != 0 && copy < have);
                if ((flags() & 0x200u) != 0)
                {
                    a1 = sext(next);
                    a0 = check();
                    a2 = sext(copy);
                    setCheck(callAt(kCrc32));
                }
                next += copy;
                have -= copy;
                if (len != 0)
                    goto leave;
            }
            else if (head() != 0)
                g.st32(head() + field, 0u);
            if (name)
            {
                setLength(0u);
                setMode(COMMENT);
                break;
            }
            setMode(HCRC);
        }
            [[fallthrough]];
        case HCRC:
            if ((flags() & 0x200u) != 0)
            {
                if (!needBits(16))
                    goto leave;
                if (hold != (check() & 0xFFFFu))
                {
                    bad(0x6A6118u); // header crc mismatch
                    break;
                }
                hold = 0;
                bits = 0;
            }
            if (head() != 0)
            {
                g.st32(head() + 0x34u, (flags() >> 9) & 1u); // hcrc
                g.st32(head() + 0x38u, 1u);                  // done
            }
            a0 = 0;
            a1 = 0;
            a2 = 0;
            {
                const uint64_t crc = callAt(kCrc32);
                setCheck(crc);
                g.st64(strm + 0x38u, crc);
            }
            setMode(TYPE);
            break;

        case DICTID:
            if (!needBits(32))
                goto leave;
            setCheck(reverse(hold));
            g.st64(strm + 0x38u, reverse(hold));
            hold = 0;
            bits = 0;
            setMode(DICT);
            [[fallthrough]];
        case DICT:
            a0 = 0;
            if (g.ld32(st + 0xCu) == 0) // havedict: RESTORE and ask for it
            {
                g.st32(strm + 4u, have);
                g.st32(strm + 0x10u, put());
                g.st32(strm, next);
                g.st32(strm + 0x14u, left());
                g.st32(st + 0x48u, bits);
                g.st64(st + 0x40u, hold);
                return finish(2u); // Z_NEED_DICT
            }
            a1 = 0;
            a2 = 0;
            {
                const uint64_t adler = callAt(kAdler32);
                setCheck(adler);
                g.st64(strm + 0x38u, adler);
            }
            setMode(TYPE);
            [[fallthrough]];
        case TYPE:
            a2 = sext(put());
            if (g.ld32(FLUSH) == 5u) // Z_BLOCK
                goto leave;
            [[fallthrough]];
        case TYPEDO:
            if (g.ld32(st + 4u) != 0) // last
            {
                dropBits(bits & 7u);
                setMode(CHECK);
                break;
            }
            if (!needBits(3))
                goto leave;
            g.st32(st + 4u, low32() & 1u);
            hold >>= 1;
            bits -= 1;
            switch (low32() & 3u)
            {
            case 0:
                setMode(STORED);
                break;
            case 1: // fixed tables
                a2 = 0x12;
                g.st32(st + 0x58u, 0x6A5800u);
                g.st32(st + 0x60u, 9u);
                g.st32(st + 0x5Cu, 0x6A6000u);
                g.st32(st + 0x64u, 5u);
                setMode(LEN);
                break;
            case 2:
                setMode(TABLE);
                break;
            default:
                bad(0x6A6130u); // invalid block type
                break;
            }
            dropBits(2);
            break;

        case STORED:
            dropBits(bits & 7u);
            if (!needBits(32))
                goto leave;
            if ((hold & 0xFFFFu) != ((hold >> 16) ^ 0xFFFFu))
            {
                bad(0x6A6148u); // invalid stored block lengths
                break;
            }
            setLength(low32() & 0xFFFFu);
            hold = 0;
            bits = 0;
            setMode(COPY);
            [[fallthrough]];
        case COPY:
        {
            uint32_t copy = length();
            a3 = sext(left());
            if (copy == 0)
            {
                setMode(TYPE);
                break;
            }
            if (have < copy)
                copy = have;
            if (left() < copy)
                copy = left();
            a0 = sext(put());
            if (copy == 0)
                goto leave;
            a1 = sext(next);
            a2 = sext(copy);
            callAt(kMemCopy);
            have -= copy;
            next += copy;
            t0 = sext(left() - copy);
            g.st32(LEFT, static_cast<uint32_t>(t0));
            g.st32(PUT, put() + copy);
            setLength(length() - copy);
            break;
        }

        case TABLE:
            if (!needBits(14))
                goto leave;
            {
                const uint32_t nlen = (low32() & 0x1Fu) + 257u;
                g.st32(st + 0x6Cu, nlen);
                hold >>= 5;
                const uint32_t ndist = (low32() & 0x1Fu) + 1u;
                g.st32(st + 0x70u, ndist);
                hold >>= 5;
                g.st32(st + 0x68u, (low32() & 0xFu) + 4u); // ncode
                hold >>= 4;
                bits -= 14;
                if (nlen > 286 || ndist > 30)
                {
                    bad(0x6A6168u); // too many length or distance symbols
                    break;
                }
            }
            g.st32(st + 0x74u, 0u); // have
            setMode(LENLENS);
            [[fallthrough]];
        case LENLENS:
        {
            const uint32_t lens = st + 0x7Cu;
            if (g.ld32(st + 0x74u) < g.ld32(st + 0x68u))
            {
                a2 = sext(lens);
                a3 = sext(kOrder);
                do
                {
                    for (;;)
                    {
                        a1 = hold & 0xFFFFu;
                        if (bits >= 3)
                            break;
                        if (!pull(false))
                            goto leave;
                    }
                    const uint32_t n = g.ld32(st + 0x74u);
                    a1 &= 7u;
                    g.st16(lens + g.ld16(kOrder + n * 2u) * 2u, static_cast<uint16_t>(a1));
                    g.st32(st + 0x74u, n + 1u);
                    dropBits(3);
                } while (g.ld32(st + 0x74u) < g.ld32(st + 0x68u));
            }
            a2 = sext(g.ld32(st + 0x74u));
            t3 = sext(lens);
            a3 = sext(st + 0x78u);
            t0 = sext(st + 0x60u);
            t1 = sext(st + 0x2FCu);
            if (static_cast<uint32_t>(a2) < 19)
            {
                t2 = t3;
                do
                {
                    g.st16(lens + g.ld16(kOrder + static_cast<uint32_t>(a2) * 2u) * 2u, 0u);
                    a0 = sext(static_cast<uint32_t>(a2) + 1u);
                    a2 = a0;
                    a1 = static_cast<uint32_t>(a2) < 19 ? 1 : 0;
                    g.st32(st + 0x74u, static_cast<uint32_t>(a0));
                } while (a1 != 0);
            }
            g.st32(st + 0x58u, st + 0x53Cu); // lencode = codes
            g.st32(st + 0x60u, 7u);
            a1 = t3;
            g.st32(st + 0x78u, st + 0x53Cu); // next
            a0 = 0;                          // CODES
            a2 = 0x13;
            const uint32_t result = static_cast<uint32_t>(callAt(kInflateTable));
            g.st32(RET, result);
            if (result != 0)
            {
                bad(0x6A6190u); // invalid code lengths set
                break;
            }
            g.st32(st + 0x74u, 0u);
            setMode(CODELENS);
        }
            [[fallthrough]];
        case CODELENS:
        {
            const uint32_t lens = st + 0x7Cu;
            const auto haveLens = [&]() { return g.ld32(st + 0x74u); };
            const auto total = [&]() { return g.ld32(st + 0x6Cu) + g.ld32(st + 0x70u); };
            if (haveLens() < total())
            {
                a3 = sext(lens);
                do
                {
                    a0 = sext(fetch(g.ld32(st + 0x58u), lowBits(g.ld32(st + 0x60u))));
                    if (bits < hereBits())
                    {
                        a1 = 1;
                        do
                        {
                            if (!pull(true))
                                goto leave;
                            a0 = sext(g.ld32(st + 0x58u));
                            fetch(static_cast<uint32_t>(a0), lowBits(g.ld32(st + 0x60u)));
                        } while (bits < hereBits());
                    }
                    const uint32_t val = hereVal();
                    a2 = val;
                    if (val < 16)
                    {
                        const uint32_t n = hereBits();
                        a1 = n;
                        while (bits < n)
                            if (!pull(false))
                                goto leave;
                        dropBits(n);
                        g.st16(lens + haveLens() * 2u, static_cast<uint16_t>(val));
                        g.st32(st + 0x74u, haveLens() + 1u);
                        continue;
                    }
                    uint32_t len, copy;
                    {
                        const uint32_t n = hereBits(), extra = val == 16 ? 2u : val == 17 ? 3u : 7u;
                        a1 = n;
                        if (!needBits(n + extra))
                            goto leave;
                        dropBits(n);
                        a0 = sext(haveLens());
                        if (val == 16)
                        {
                            if (haveLens() == 0)
                            {
                                bad(0x6A61B0u); // invalid bit length repeat
                                break;
                            }
                            len = g.ld16(lens + (haveLens() - 1u) * 2u);
                            copy = 3u + (low32() & 3u);
                        }
                        else
                        {
                            len = 0;
                            copy = (val == 17 ? 3u : 11u) + (low32() & (val == 17 ? 7u : 0x7Fu));
                        }
                        dropBits(extra);
                    }
                    if (total() < haveLens() + copy)
                    {
                        bad(0x6A61B0u); // invalid bit length repeat
                        break;
                    }
                    a0 = sext(0xFFFFFFFFu);
                    a1 = sext(lens);
                    while (copy--)
                    {
                        g.st16(lens + haveLens() * 2u, static_cast<uint16_t>(len));
                        g.st32(st + 0x74u, haveLens() + 1u);
                    }
                } while (haveLens() < total());
            }
            if (mode() == BAD)
                break;
            // build the length / literal and distance tables
            const uint32_t codes = st + 0x53Cu, nextAt = st + 0x78u, work = st + 0x2FCu;
            a2 = sext(g.ld32(st + 0x6Cu));
            a0 = 1; // LENS
            g.st32(st + 0x58u, codes);
            a1 = sext(lens);
            g.st32(st + 0x60u, 9u);
            a3 = sext(nextAt);
            g.st32(nextAt, codes);
            t0 = sext(st + 0x60u);
            t1 = sext(work);
            uint32_t result = static_cast<uint32_t>(callAt(kInflateTable));
            g.st32(RET, result);
            if (result != 0)
            {
                bad(0x6A61D0u); // invalid literal/lengths set
                break;
            }
            a3 = sext(nextAt);
            a2 = sext(g.ld32(st + 0x70u));
            g.st32(st + 0x5Cu, g.ld32(nextAt)); // distcode
            g.st32(st + 0x64u, 6u);
            a1 = sext(st + g.ld32(st + 0x6Cu) * 2u + 0x7Cu);
            t1 = sext(work);
            a0 = 2; // DISTS
            t0 = sext(st + 0x64u);
            result = static_cast<uint32_t>(callAt(kInflateTable));
            g.st32(RET, result);
            if (result != 0)
            {
                bad(0x6A61F0u); // invalid distances set
                break;
            }
            setMode(LEN);
        }
            [[fallthrough]];
        case LEN:
        {
            if (have >= 6 && left() >= 258) // inflate_fast
            {
                g.st32(strm + 0x14u, left());
                g.st32(strm + 0x10u, put());
                g.st32(strm, next);
                g.st32(strm + 4u, have);
                g.st64(st + 0x40u, hold);
                g.st32(st + 0x48u, bits);
                a0 = strm64;
                a1 = sext(g.ld32(OUT));
                callAt(0x222768u);
                a1 = sext(g.ld32(strm + 0x10u));
                g.st32(PUT, static_cast<uint32_t>(a1));
                a2 = sext(g.ld32(strm + 0x14u));
                g.st32(LEFT, static_cast<uint32_t>(a2));
                next = g.ld32(strm);
                have = g.ld32(strm + 4u);
                hold = g.ld64(st + 0x40u);
                bits = g.ld32(st + 0x48u);
                break;
            }
            const uint32_t lencode = g.ld32(st + 0x58u);
            a3 = sext(fetch(lencode, lowBits(g.ld32(st + 0x60u))));
            if (bits < hereBits())
            {
                a1 = 1;
                do
                {
                    if (!pull(true))
                        goto leave;
                    a2 = sext(fetch(g.ld32(st + 0x58u), lowBits(g.ld32(st + 0x60u))));
                } while (bits < hereBits());
            }
            if (hereOp() != 0 && (hereOp() & 0xF0u) == 0) // a second-level table
            {
                g.stu32(LAST, g.ldu32(HERE));
                a3 = 1;
                const uint32_t lastOp = g.ld8(LAST), lastBits = g.ld8(LAST + 1u), lastVal = g.ld16(LAST + 2u);
                const auto index = [&]() { return lastVal + (lowBits(lastBits + lastOp) >> (lastBits & 31u)); };
                a2 = sext(g.ld32(st + 0x58u));
                t0 = sext(fetch(g.ld32(st + 0x58u), index()));
                while (bits < lastBits + hereBits())
                {
                    a0 = lastVal;
                    if (have == 0)
                        goto leave;
                    pull(false);
                    a2 = sext(fetch(g.ld32(st + 0x58u), index()));
                }
                dropBits(lastBits);
            }
            dropBits(hereBits());
            setLength(hereVal());
            const uint32_t op = hereOp();
            if (op == 0)
                setMode(LIT);
            else if ((op & 0x20u) != 0)
                setMode(TYPE); // end of block
            else if ((op & 0x40u) != 0)
                bad(0x6A6208u); // invalid literal/length code
            else
            {
                g.st32(st + 0x54u, op & 0xFu); // extra
                setMode(LENEXT);
            }
            break;
        }

        case LENEXT:
        {
            const uint32_t extra = g.ld32(st + 0x54u);
            if (extra != 0)
            {
                if (!needBits(extra))
                    goto leave;
                setLength(length() + lowBits(extra));
                dropBits(extra);
            }
            setMode(DIST);
        }
            [[fallthrough]];
        case DIST:
        {
            a0 = sext(fetch(g.ld32(st + 0x5Cu), lowBits(g.ld32(st + 0x64u))));
            if (bits < hereBits())
            {
                a1 = 1;
                do
                {
                    if (!pull(true))
                        goto leave;
                    t0 = sext(fetch(g.ld32(st + 0x5Cu), lowBits(g.ld32(st + 0x64u))));
                } while (bits < hereBits());
            }
            if ((hereOp() & 0xF0u) == 0) // a second-level table
            {
                a3 = sext(g.ldu32(HERE));
                g.stu32(LAST, g.ldu32(HERE));
                a3 = 1;
                const uint32_t lastOp = g.ld8(LAST), lastBits = g.ld8(LAST + 1u), lastVal = g.ld16(LAST + 2u);
                const auto index = [&]() { return lastVal + (lowBits(lastBits + lastOp) >> (lastBits & 31u)); };
                a2 = sext(g.ld32(st + 0x5Cu));
                a0 = sext(fetch(g.ld32(st + 0x5Cu), index()));
                while (bits < lastBits + hereBits())
                {
                    a0 = lastVal;
                    if (have == 0)
                        goto leave;
                    pull(false);
                    a2 = sext(g.ld32(st + 0x5Cu));
                    fetch(g.ld32(st + 0x5Cu), index());
                }
                dropBits(lastBits);
            }
            dropBits(hereBits());
            if ((hereOp() & 0x40u) != 0)
            {
                bad(0x6A6228u); // invalid distance code
                break;
            }
            g.st32(st + 0x50u, hereVal()); // offset
            setMode(DISTEXT);
            g.st32(st + 0x54u, hereOp() & 0xFu);
        }
            [[fallthrough]];
        case DISTEXT:
        {
            const uint32_t extra = g.ld32(st + 0x54u);
            if (extra != 0)
            {
                if (!needBits(extra))
                    goto leave;
                g.st32(st + 0x50u, g.ld32(st + 0x50u) + lowBits(extra));
                dropBits(extra);
            }
            a3 = sext(g.ld32(OUT));
            t0 = sext(left());
            if (g.ld32(st + 0x34u) + g.ld32(OUT) - left() < g.ld32(st + 0x50u)) // whave + out - left < offset
            {
                bad(0x6A6240u); // invalid distance too far back
                break;
            }
            setMode(MATCH);
        }
            [[fallthrough]];
        case MATCH:
        {
            a0 = sext(g.ld32(OUT));
            if (left() == 0)
                goto leave;
            const uint32_t offset = g.ld32(st + 0x50u);
            uint32_t copy = g.ld32(OUT) - left(), from;
            if (copy < offset) // copy from the window
            {
                copy = offset - copy;
                const uint32_t write = g.ld32(st + 0x38u), window = g.ld32(st + 0x3Cu);
                if (write < copy)
                {
                    copy -= write;
                    from = window + (g.ld32(st + 0x30u) - copy);
                }
                else
                    from = window + (write - copy);
                a1 = sext(length());
                if (length() < copy)
                    copy = length();
            }
            else // copy from the output
            {
                from = put() - offset;
                copy = length();
                a1 = sext(copy);
            }
            if (left() < copy)
                copy = left();
            a2 = sext(left() - copy);
            g.st32(LEFT, static_cast<uint32_t>(a2));
            setLength(length() - copy);
            do
            {
                const uint8_t b = g.ld8(from);
                --copy;
                a3 = sext(put());
                ++from;
                g.st8(static_cast<uint32_t>(a3), b);
                a3 = sext(static_cast<uint32_t>(a3) + 1u);
                g.st32(PUT, static_cast<uint32_t>(a3));
            } while (copy != 0);
            a0 = sext(from);
            if (length() == 0)
                setMode(LEN);
            break;
        }

        case LIT:
            t0 = sext(left());
            a0 = sext(put());
            if (left() == 0)
                goto leave;
            t0 = sext(left() - 1u);
            g.st32(LEFT, static_cast<uint32_t>(t0));
            g.st8(put(), static_cast<uint8_t>(length()));
            setMode(LEN);
            a0 = sext(put() + 1u);
            g.st32(PUT, static_cast<uint32_t>(a0));
            break;

        case CHECK:
            if (g.ld32(st + 8u) != 0) // wrap
            {
                if (!needBits(32))
                    goto leave;
                a2 = sext(left());
                const uint32_t out = g.ld32(OUT) - left();
                a1 = sext(out);
                g.st32(OUT, out);
                g.st64(strm + 0x18u, g.ld64(strm + 0x18u) + out); // total_out
                g.st64(st + 0x20u, g.ld64(st + 0x20u) + out);     // total
                if (out != 0)
                {
                    a2 = sext(out);
                    a0 = check();
                    if (flags() != 0)
                    {
                        a3 = sext(put());
                        a1 = sext(put() - out);
                        setCheck(callAt(kCrc32));
                    }
                    else
                    {
                        t0 = sext(put());
                        a1 = sext(put() - out);
                        setCheck(callAt(kAdler32));
                    }
                    g.st64(strm + 0x38u, check());
                }
                g.st32(OUT, left());
                a1 = check();
                if ((flags() != 0 ? hold : reverse(hold)) != check())
                {
                    bad(0x6A6260u); // incorrect data check
                    break;
                }
                hold = 0;
                bits = 0;
            }
            setMode(LENGTH);
            [[fallthrough]];
        case LENGTH:
            if (g.ld32(st + 8u) != 0 && flags() != 0)
            {
                if (!needBits(32))
                    goto leave;
                if (hold != g.ld32(st + 0x20u)) // the low word of total
                {
                    bad(0x6A6278u); // incorrect length check
                    break;
                }
                hold = 0;
                bits = 0;
            }
            setMode(DONE);
            [[fallthrough]];
        case DONE:
            a0 = 1;
            g.st32(RET, 1u); // Z_STREAM_END
            goto leave;
        case BAD:
            a1 = sext(0xFFFFFFFDu);
            g.st32(RET, 0xFFFFFFFDu); // Z_DATA_ERROR
            goto leave;
        case MEM:
            return finish(0xFFFFFFFCu); // Z_MEM_ERROR
        default: // SYNC
            return finish(0xFFFFFFFEu);
        }
    }

leave:
    // RESTORE, then the window, the totals and the check
    a2 = sext(put());
    g.st32(strm + 0x10u, put());
    a3 = sext(left());
    g.st32(strm, next);
    g.st32(strm + 0x14u, left());
    g.st32(strm + 4u, have);
    g.st64(st + 0x40u, hold);
    g.st32(st + 0x48u, bits);
    {
        a1 = sext(g.ld32(OUT));
        bool update = g.ld32(st + 0x30u) != 0; // wsize
        if (!update)
        {
            t0 = sext(g.ld32(OUT));
            update = mode() < CHECK && g.ld32(OUT) != g.ld32(strm + 0x14u);
        }
        if (update)
        {
            a0 = strm64;
            if (callAt(0x2126F0u) != 0) // updatewindow
            {
                setMode(MEM);
                return finish(0xFFFFFFFCu);
            }
        }
    }
    {
        const uint32_t in = g.ld32(IN) - g.ld32(strm + 4u);
        g.st32(IN, in);
        const uint32_t out = g.ld32(OUT) - g.ld32(strm + 0x14u);
        a2 = sext(out);
        g.st32(OUT, out);
        a3 = sext(in);
        g.st64(strm + 0x18u, g.ld64(strm + 0x18u) + out); // total_out
        g.st64(strm + 8u, g.ld64(strm + 8u) + in);        // total_in
        g.st64(st + 0x20u, g.ld64(st + 0x20u) + out);     // total
        if (g.ld32(st + 8u) != 0 && out != 0)
        {
            a2 = sext(out);
            a1 = sext(g.ld32(strm + 0x10u) - out);
            a0 = check();
            setCheck(callAt(flags() != 0 ? kCrc32 : kAdler32));
            g.st64(strm + 0x38u, check());
        }
        const uint32_t withLast = g.ld32(st + 0x48u) + (g.ld32(st + 4u) != 0 ? 64u : 0u);
        g.st32(strm + 0x34u, withLast + (mode() == TYPE ? 128u : 0u)); // data_type
        t0 = sext(in);
        uint32_t result = g.ld32(RET);
        if (((in == 0 && out == 0) || g.ld32(FLUSH) == 4u) && result == 0)
            result = 0xFFFFFFFBu; // Z_BUF_ERROR
        g.st32(RET, result);
        finish(result);
    }
}
