// Hand-written game functions 0x212848 to 0x21AAF8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x212848 Inflate_212848
//   0x2142C8 CloseHandle24
//   0x214348 Call212570Mode15
//   0x214370 InflateTable_214370
//   0x2149B0 CallMallocProduct_2149B0
//   0x2149D0 FreeSecond
//   0x2149F0 AddIfListEmpty_702D30
//   0x214A90 FontCreate_214A90
//   0x214D00 ReadEntryTable_214D00
//   0x214E40 ReadEntryTable_214E40
//   0x214F80 SortByBucket_214F80
//   0x215088 FontDrawLine_215088
//   0x2157B8 FontDrawTextBox_2157B8
//   0x215DD8 MeasureTextWidth_215DD8
//   0x216108 FontMeasureTextBox_216108
//   0x216678 FontInitGlyphCache_216678
//   0x216A80 UnpackGlyph_216A80
//   0x216C70 CacheGlyphs
//   0x216DC8 StaticInitDestroy_702D30
//   0x216EA0 GetCurrent702D34
//   0x216EC0 ForEachInList_702D34
//   0x216F08 Const1_75
//   0x216F18 SetGlobal5C02AC_216F18
//   0x216F28 CreateFirstIfEmpty_702D34
//   0x216F90 Call217860Fields4C
//   0x216FC0 Call217908Fields44
//   0x216FF0 LoadAndRelocateTable
//   0x217090 Dtor_6A6518
//   0x217170 Call217748
//   0x217190 DrawTextAt_217190
//   0x2172B0 DrawTextAt_2172B0
//   0x2173B0 ApplyWithTag
//   0x2174A8 Call2175B8Then215DD8
//   0x217510 Start2157B8At
//   0x217598 ResetFont25C
//   0x2175B8 InitState25C
//   0x2175F8 Set25C_216108
//   0x217650 SetSlotRecord_702D34
//   0x2176A8 Reset25C_216C70
//   0x2176F0 Set25C_216C70b
//   0x217748 FlushPending28C
//   0x2177B8 ReadSizedBlock_2177B8
//   0x217860 ReadSizedBlock_217860
//   0x217908 ReadSizedBlock_217908
//   0x2179B0 ReadSizedBlock16
//   0x217A58 Dtor_6A6570
//   0x217B08 StaticInit_216DC8
//   0x217B28 StaticDestroy_216DC8
//   0x217B48 ReadCollision_217B48
//   0x217D70 SegmentHitPolygons_217D70
//   0x2182D8 SplitSegmentBsp_2182D8
//   0x218558 QuerySegmentBsp_218558
//   0x218748 Clear48_RetObj
//   0x218780 Dtor_218780
//   0x2187F8 AddMeshTriangles_2187F8
//   0x218A40 BuildWorldSector_218A40
//   0x218E00 InsertPolygonBsp_218E00
//   0x219028 FindOrAddSequence
//   0x2191A0 FindOrAddPairEntry_2191A0
//   0x219350 BuildBspTree_219350
//   0x219720 BuildBspNode_219720
//   0x219978 CreateParts_219978
//   0x219A30 Dtor_219A30
//   0x219AC0 Call2187F8Swapped
//   0x219AF0 Start25CBC8_219AC0
//   0x219B28 GetPair2191A0
//   0x219BB0 FindOrAddVertex_219BB0
//   0x219D08 ComputePolygonPlane_219D08
//   0x21A130 PolygonArea_24EAA0
//   0x21A288 ClassifyPolygon_21A288
//   0x21A468 ClipPolygonBehind_21A468
//   0x21A758 PartitionPolygons_21A758
//   0x21AA50 Create3_5C02BC
//   0x21AAB8 Release3_5C02BC
//   0x21AAF8 NegateVec4

// ===== 0x212848 Inflate_212848 (was 00212848_Inflate_212848.cpp) =====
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
namespace fn_00212848 {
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
} // namespace fn_00212848

// ===== 0x2142C8 CloseHandle24 (was 002142c8_CloseHandle24.cpp) =====
// 0x2142C8 CloseHandle24(obj): -2 for no obj, no handle at obj+0x24 or no close function at obj+0x2C. Otherwise,
// when the handle's +0x3C is set, close(word obj+0x30, it) first; then close(word obj+0x30, handle), obj+0x24 = 0,
// and 0.
#include "ps2x_decomp.h"
namespace fn_002142c8 {
PS2X_DECOMP(0x2142C8, CloseHandle24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    const uint32_t handle = ld32(rdram, obj + 0x24u);
    setReg(ctx, 5, handle);
    if (handle == 0)
    {
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    const uint32_t closeFn = ld32(rdram, obj + 0x2Cu);
    if (closeFn == 0)
    {
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    const uint32_t inner = ld32(rdram, handle + 0x3Cu);
    setReg(ctx, 2, closeFn);
    if (inner != 0)
        call(rdram, ctx, runtime, closeFn, {ld32(rdram, obj + 0x30u), inner});
    const uint32_t closeAgain = ld32(rdram, obj + 0x2Cu);
    setReg(ctx, 2, closeAgain);
    call(rdram, ctx, runtime, closeAgain, {ld32(rdram, obj + 0x30u), ld32(rdram, obj + 0x24u)});
    st32(rdram, obj + 0x24u, 0);
    ret(ctx, 0);
}
} // namespace fn_002142c8

// ===== 0x214348 Call212570Mode15 (was 00214348_Call212570Mode15.cpp) =====
// 0x214348 Call212570Mode15(a, b, c): 0x212570(a, 15, b, c).
#include "ps2x_decomp.h"
namespace fn_00214348 {
PS2X_DECOMP(0x214348, Call212570Mode15, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 15);
    call(rdram, ctx, runtime, 0x212570u);
    retVoid(ctx);
}
} // namespace fn_00214348

// ===== 0x214370 InflateTable_214370 (was 00214370_InflateTable_214370.cpp) =====
// 0x214370 InflateTable(type, lens, codes, table, bits, work): zlib 1.2.3 inftrees.c inflate_table. Builds the
// decoding table for a set of Huffman code lengths (type 0 the code-length code, 1 literal / lengths, 2
// distances): counts the lengths, picks root = *bits clamped to [min, max], fails (-1) for an over-subscribed or an
// incomplete set (allowed only for one length-1 code outside type 0), sorts the symbols by length into work, then
// fills the root table and the sub-tables it points to (codes are {op, bits, val}; type 1 / 2 take op / val from
// lext / lbase (0x6A6358 / 0x6A6318) or dext / dbase (0x6A63D8 / 0x6A6398)) and the invalid-code entries left
// over. Returns 1 when a literal / length table would pass ENOUGH - MAXD (1456) entries, else 0; *table moves past
// what was used and *bits gets root. The locals are kept in the frame where the game keeps them.
#include "ps2x_decomp.h"
namespace fn_00214370 {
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
} // namespace fn_00214370

// ===== 0x2149B0 CallMallocProduct_2149B0 (was 002149b0_CallMallocProduct_2149B0.cpp) =====
// 0x2149B0 CallMallocProduct_2149B0(x, n, size): 0x3151C8 (Malloc) with a0 = n * size (R5900 three-operand mult, lo/hi set too), a1/a2 as they are; returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_002149b0 {
PS2X_DECOMP(0x2149B0, CallMallocProduct_2149B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 1))) * static_cast<int32_t>(arg(ctx, 2));
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    setReg64(ctx, 4, ctx->lo);
    call(rdram, ctx, runtime, 0x3151C8u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002149b0

// ===== 0x2149D0 FreeSecond (was 002149d0_FreeSecond.cpp) =====
// 0x2149D0 FreeSecond(unused, p): free(p) (0x315218); returns what it returns.
#include "ps2x_decomp.h"
namespace fn_002149d0 {
PS2X_DECOMP(0x2149D0, FreeSecond, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x315218u, {arg(ctx, 1)});
    retVoid(ctx);
}
} // namespace fn_002149d0

// ===== 0x2149F0 AddIfListEmpty_702D30 (was 002149f0_AddIfListEmpty_702D30.cpp) =====
// 0x2149F0 AddIfListEmpty_702D30(item): the list at 0x702D30 {+0 count, +4 head, +8 tail} with 12-byte links
// {+0 item, +4 next, +8 prev}: when its first link holds an item, returns that item; otherwise appends a new link
// (0x202160) for item and returns the new count.
#include "ps2x_decomp.h"
namespace fn_002149f0 {
PS2X_DECOMP(0x2149F0, AddIfListEmpty_702D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t item = arg(ctx, 0);
    constexpr uint32_t kList = 0x702D30u;
    const uint32_t head = g.ld32(kList + 0x4u);
    const uint32_t first = head != 0 ? g.ld32(head) : 0u;
    if (first != 0)
    {
        ret(ctx, first);
        return;
    }
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t tail = g.ld32(kList + 0x8u);
    g.st32(link + 0x0u, item);
    g.st32(link + 0x8u, tail);
    g.st32(link + 0x4u, 0);
    if (tail != 0)
        g.st32(tail + 0x4u, link);
    if (g.ld32(kList + 0x4u) == 0)
        g.st32(kList + 0x4u, link);
    g.st32(kList + 0x8u, link);
    const uint32_t count = g.ld32(kList + 0x0u) + 1u;
    g.st32(kList + 0x0u, count);
    ret(ctx, count);
}
} // namespace fn_002149f0

// ===== 0x214A90 FontCreate_214A90 (was 00214a90_FontCreate_214A90.cpp) =====
// 0x214A90 FontCreate(font, stream): sets up a font object from a stream. Allocates the 0x28-byte header
// (0x2023C0) and reads it, clears the font's lists and counters, then reads the header's entry count of 8-byte
// chunk headers; types 0-4 go to their readers (0x214D00, 0x214E40, 0x216F90, 0x216FC0, 0x216FF0, the game's jump
// table at 0x6A6500), others are skipped. After 0x2149F0, the shared white 4x4 texture (0x5C02A4) is made the
// first time: a 4x4 raster filled with 0xFF and a 16-entry white palette, with the 0x702D40 state reset (0.5
// scales). The font points at 0x5C02A0 twice and is sorted (0x214F80). Returns the font.
#include "ps2x_decomp.h"
namespace fn_00214a90 {
PS2X_DECOMP(0x214A90, FontCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t font64 = reg64(ctx, 4), stream64 = reg64(ctx, 5);
    const uint32_t font = static_cast<uint32_t>(font64);
    const Frame frame(ctx, 0x60);
    const int saves[4][2] = {{16, 0x50}, {17, 0x40}, {18, 0x30}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t whiteTexture = 0x5C02A4u, drawState = 0x702D40u;

    g.st32(font + 0x298u, 0x6A6518u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u}); // allocate the header
    const uint64_t header64 = reg64(ctx, 2);
    g.st32(font + 0x18u, static_cast<uint32_t>(header64));
    setReg64(ctx, 4, stream64);
    setReg64(ctx, 5, header64);
    setReg(ctx, 6, 0x28u);
    setReg(ctx, 7, 1u);
    call(rdram, ctx, runtime, 0x205F68u, {}); // read the header
    call(rdram, ctx, runtime, 0x3124F4u, {font + 0x1Cu, 0u, 0x14u}); // memset
    call(rdram, ctx, runtime, 0x3124F4u, {font + 0x30u, 0u, 0x14u});
    for (uint32_t off = 0x44u; off <= 0x58u; off += 4u)
        g.st32(font + off, 0u);
    g.st32(font + 0x288u, 0u);
    g.st32(font + 0x28Cu, 0u);
    g.st32(font + 0x290u, 0u);

    if (g.ld16(g.ld32(font + 0x18u) + 2u) != 0)
    {
        const uint32_t chunk = frame.at(0);
        static const uint32_t readers[5] = {0x214D00u, 0x214E40u, 0x216F90u, 0x216FC0u, 0x216FF0u};
        int32_t i = 0;
        do
        {
            setReg64(ctx, 4, stream64);
            setReg(ctx, 5, chunk);
            setReg(ctx, 6, 8u);
            setReg(ctx, 7, 1u);
            call(rdram, ctx, runtime, 0x205F68u, {}); // read the chunk header
            const uint32_t type = g.ld16(chunk);
            if (type < 5u)
            {
                setReg64(ctx, 4, font64);
                setReg(ctx, 5, chunk);
                setReg64(ctx, 6, stream64);
                call(rdram, ctx, runtime, readers[type], {});
            }
            ++i;
        } while (i < static_cast<int32_t>(g.ld16(g.ld32(font + 0x18u) + 2u)));
    }

    setReg64(ctx, 4, font64);
    call(rdram, ctx, runtime, 0x2149F0u, {});
    if (g.ld32(whiteTexture) == 0)
    {
        call(rdram, ctx, runtime, 0x2286C0u, {4u, 4u, 4u, 0x4504u}); // RwRasterCreate(4, 4, 4, type)
        const uint64_t raster64 = reg64(ctx, 2);
        const uint32_t raster = static_cast<uint32_t>(raster64);
        setReg64(ctx, 4, raster64);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 1u);
        call(rdram, ctx, runtime, 0x2287C8u, {}); // RwRasterLock(raster, 0, write)
        const uint64_t pixels64 = reg64(ctx, 2);
        setReg64(ctx, 4, pixels64);
        setReg(ctx, 5, 0xFFu);
        setReg(ctx, 6, g.ld32(raster + 0x18u) << 2);
        call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(pixels, 0xFF, stride * 4)
        setReg64(ctx, 4, raster64);
        call(rdram, ctx, runtime, 0x2282C0u, {}); // RwRasterUnlock
        setReg64(ctx, 4, raster64);
        setReg(ctx, 5, 1u);
        call(rdram, ctx, runtime, 0x2284C0u, {}); // RwRasterLockPalette(raster, write)
        uint32_t palette = static_cast<uint32_t>(reg64(ctx, 2));
        for (int32_t k = 15; k >= 0; --k, palette += 4u)
        {
            g.st8(palette + 3u, 0xFFu);
            g.st8(palette + 2u, 0xFFu);
            g.st8(palette + 1u, 0xFFu);
            g.st8(palette, 0xFFu);
        }
        setReg64(ctx, 4, raster64);
        call(rdram, ctx, runtime, 0x228340u, {}); // RwRasterUnlockPalette
        setReg64(ctx, 4, raster64);
        call(rdram, ctx, runtime, 0x22AD40u, {}); // RwTextureCreate
        g.st32(whiteTexture, static_cast<uint32_t>(reg64(ctx, 2)));
        ctx->f[0] = 0.5f;
        g.stf(drawState + 0x14u, 0.5f);
        g.st8(drawState + 4u, 0u);
        g.st32(drawState + 8u, 0u);
        g.st32(drawState + 0xCu, 0u);
        g.stf(drawState + 0x10u, 0.5f);
    }
    g.st32(font + 0x27Cu, 0x5C02A0u);
    g.st32(font + 0x284u, 0x5C02A0u);
    setReg64(ctx, 4, font64);
    call(rdram, ctx, runtime, 0x214F80u, {}); // sort
    setReg64(ctx, 2, font64);
    retVoid(ctx);
}
} // namespace fn_00214a90

// ===== 0x214D00 ReadEntryTable_214D00 (was 00214d00_ReadEntryTable_214D00.cpp) =====
// 0x214D00 ReadEntryTable(obj, a, b): reads a sized block into obj+0x20 (header) / +0x24 (0x18-byte entries)
// (ReadSizedBlock_2177B8(a, b, ..)), then builds a lookup table by entry id: the size (+0x2C) is the largest of the
// entry count (header +8) and the ids (an id of 0xFFFF counts as 0); a block of size + 1 words (0x202490(.., 2),
// at +0x28) is cleared ((size * 4) | 1 bytes) and each entry is put at its id (0xFFFF: its own index). +0x1C =
// FindResource_1B44D0(+0x18's +8). Returns what the read returned.
#include "ps2x_decomp.h"
namespace fn_00214d00 {
PS2X_DECOMP(0x214D00, ReadEntryTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t base = obj + 0x1Cu; // {+0 resource, +4 header, +8 entries, +0xC table, +0x10 size}

    const uint32_t result = call(rdram, ctx, runtime, 0x2177B8u, {a, b, obj + 0x20u, obj + 0x24u}); // ReadSizedBlock_2177B8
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
} // namespace fn_00214d00

// ===== 0x214E40 ReadEntryTable_214E40 (was 00214e40_ReadEntryTable_214E40.cpp) =====
// 0x214E40 ReadEntryTable_214E40(obj, a, b): ReadEntryTable_214D00 for the second table: obj+0x34 (header) / +0x38 (0x18-byte entries)
// (ReadSizedBlock_2177B8(a, b, ..)), then builds a lookup table by entry id: the size (+0x40) is the largest of the
// entry count (header +8) and the ids (an id of 0xFFFF counts as 0); a block of size + 1 words (0x202490(.., 2),
// at +0x3C) is cleared ((size * 4) | 1 bytes) and each entry is put at its id (0xFFFF: its own index). +0x30 =
// FindResource_1B44D0(+0x18's +8). Returns what the read returned.
#include "ps2x_decomp.h"
namespace fn_00214e40 {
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
} // namespace fn_00214e40

// ===== 0x214F80 SortByBucket_214F80 (was 00214f80_SortByBucket_214F80.cpp) =====
// 0x214F80 SortByBucket(table): sorts the table's 6-byte entries (+0x48; the count is the u16 at +8 of the header
// at +0x44) into 64 buckets in place, bucket = (first u16 + second u16) & 0x3F. For each bucket in turn, its start
// (+0x5C + 8 * bucket) is where the entries not placed yet begin; every later entry in that bucket is swapped to the
// front (through a 6-byte copy on the stack) and the bucket's count (+0x60 + 8 * bucket) goes up. Returns the
// address of the last count, or 0 with no header.
#include "ps2x_decomp.h"
namespace fn_00214f80 {
PS2X_DECOMP(0x214F80, SortByBucket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t temp = frame.at(0);

    const uint32_t header = g.ld32(table + 0x44u);
    if (header == 0)
        return ret(ctx, 0);
    int32_t left = g.ld16(header + 8u);
    uint32_t next = g.ld32(table + 0x48u);
    uint32_t countAt = 0;
    for (uint32_t bucket = 0; bucket < 64; ++bucket)
    {
        countAt = table + 0x60u + 8u * bucket;
        g.st32(table + 0x5Cu + 8u * bucket, next);
        g.st32(countAt, 0);
        uint32_t entry = next;
        for (int32_t n = left; n > 0; --n, entry += 6)
        {
            if (((g.ld16(entry) + g.ld16(entry + 2u)) & 0x3Fu) != bucket)
                continue;
            if (entry != next)
            {
                g.stu32(temp, g.ldu32(next));
                g.st16(temp + 4u, g.ld16(next + 4u));
                g.stu32(next, g.ldu32(entry));
                g.st16(next + 4u, g.ld16(entry + 4u));
                g.stu32(entry, g.ldu32(temp));
                g.st16(entry + 4u, g.ld16(temp + 4u));
            }
            g.st32(countAt, g.ld32(countAt) + 1u);
            next += 6;
        }
        left -= static_cast<int32_t>(g.ld32(countAt));
    }
    ret(ctx, countAt);
}
} // namespace fn_00214f80

// ===== 0x215088 FontDrawLine_215088 (was 00215088_FontDrawLine_215088.cpp) =====
// 0x215088 FontDrawLine(font, text, pen, target, width f12, size f13): draws one line of text (the characters as
// FontDrawTextBox 0x2157B8 reads them) from pen {x, y} until a newline, the end, or x past pen.x + width. Each
// visible glyph is one 4-vertex Im2D strip (RwEngine at 0x730FD8: +0x10 SetRenderState, +0x20 Im2DRenderPrimitive)
// with the glyph's offsets / size (+4 / +5 / +6 / +7 bytes) and UVs (+8..+0x14) scaled by size / font height
// (times 0.857, or 0.643 with the global flag), z from 0x730FE0, 1 / the camera's near plane (0x1D8660 +0x80), the
// current colour (its alpha from font+0x27C); the raster is set again only when the font changes. Advances add
// kerning pairs (font+0x44, buckets at font+0x5C). Codes 1-4 as in FontDrawTextBox. Returns where it stopped (0 at
// the end of the text).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00215088 {
PS2X_DECOMP(0x215088, FontDrawLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), pen = arg(ctx, 2);
    uint32_t text = arg(ctx, 1);
    const float size = ctx->f[13];
    const Frame frame(ctx, 0x210);
    const int saves[9][2] = {{17, 0x190}, {18, 0x180}, {20, 0x160}, {21, 0x150}, {16, 0x1A0},
                             {19, 0x170}, {22, 0x140}, {23, 0x130}, {30, 0x120}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x110), reg64(ctx, 31));
    for (int f = 20; f < 32; ++f)
        g.stf(frame.at(0x1B0u + static_cast<uint32_t>(f - 20) * 8u), ctx->f[f]);
    const uint32_t verts = frame.at(0), charAt = frame.at(0x100), limitAt = frame.at(0x104);
    constexpr uint32_t kGlobals = 0x33830Cu, kEngine = 0x730FD8u, kScratchGlyph = 0x702D40u;
    const auto smallScale = [&]() { return g.ld32(g.ld32(kGlobals) + 0x198u) != 0; };
    const auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10u), {state, value});
    };

    // PS2RECOMP-QUIRK: div.s / mul.s / add.s / sub.s / cvt.s.w / cvt.w.s / c.lt.s with host float rules
    const float perPixel = div_s(size, cvtsw(static_cast<int32_t>(g.ld16(g.ld32(font + 0x18u) + 4u))));
    g.stf(limitAt, ctx->f[12]);
    const float scale = mul_s(perPixel, fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
    call(rdram, ctx, runtime, 0x1D8660u, {g.ld32(kGlobals)}); // the camera
    const uint32_t camera = static_cast<uint32_t>(reg64(ctx, 2));
    const int32_t sizeInt = cvtws(size);
    g.st8(kScratchGlyph + 5u, static_cast<uint8_t>(sizeInt));
    g.st8(kScratchGlyph + 7u, static_cast<uint8_t>(sizeInt));
    const float recipZ = div_s(1.0f, g.ldf(camera + 0x80u));
    const float penY = g.ldf(pen + 4u);
    float x = g.ldf(pen);
    renderState(9, 2);
    renderState(10, 3);
    renderState(11, 5);

    // the game's a2, a3, t0, t1 as the loop leaves them, which the calls see
    // (whole 64-bit registers: after a call they hold what the callee left)
    uint64_t regs[4];
    const auto reload = [&]() { for (int k = 0; k < 4; ++k) regs[k] = reg64(ctx, 6 + k); };
    const auto sync = [&]() { for (int k = 0; k < 4; ++k) setReg64(ctx, 6 + k, regs[k]); };
    uint64_t &a2 = regs[0], &a3 = regs[1], &t0 = regs[2], &t1 = regs[3];
    reload();
    uint32_t raster = 0, prev = 0;
    while (text != 0)
    {
        float stepX = scale, stepY = perPixel;
        const uint32_t savedFont = g.ld32(font + 0x278u);
        const uint32_t hiOff = g.ld32(font + 0x264u);
        g.st32(font + 0x280u, g.ld32(font + 0x284u));
        g.st32(font + 0x274u, savedFont);
        const uint32_t charMask = g.ld8(font + 0x25Cu);
        t1 = 0;
        a3 = charMask;
        t0 = sext(savedFont);
        const auto readChar = [&](uint32_t p) { return g.ld8(p) | (g.ld8(p + hiOff) & charMask) << 8; };
        const uint32_t c = readChar(text);
        g.st16(charAt, static_cast<uint16_t>(c));
        uint32_t glyph = 0;
        if (c != 0)
        {
            const uint32_t stride = g.ld32(font + 0x260u);
            a2 = sext(stride);
            text += stride;
            if (c == 10)
                ;
            else if (c < 5) // a control code and its argument
            {
                const uint32_t argument = (readChar(text) - 1u) & 0xFFFFu;
                text += stride;
                const uint32_t code = g.ld16(charAt);
                a2 = code;
                if (code == 2)
                    g.st16(charAt, 0u);
                else if (code == 1) // colour
                {
                    const uint32_t colour = argument != 0 ? g.ld32(font + 0x50u) + argument * 4u : g.ld32(font + 0x27Cu);
                    g.st32(font + 0x280u, colour);
                    g.st32(font + 0x284u, colour);
                }
                else if (code == 3) // an icon, unscaled vertically
                {
                    g.st32(font + 0x274u, g.ld32(font + 0x30u));
                    stepY = 1.0f;
                    glyph = g.ld32(g.ld32(font + 0x3Cu) + argument * 4u);
                    t1 = sext(glyph);
                    g.st32(font + 0x280u, 0x5C02A0u);
                    stepX = fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u);
                }
                else if (code == 4 && g.ld32(0x5C02A8u) != 0) // the alternative font, or back
                {
                    g.st32(font + 0x274u, g.ld32(0x5C02A4u));
                    if (argument == 0)
                        g.st32(font + 0x274u, g.ld32(font + 0x1Cu));
                    g.st32(font + 0x278u, g.ld32(font + 0x274u));
                }
            }
            else // a glyph
            {
                if (!(g.ld16(font + 0x2Cu) < c))
                {
                    glyph = g.ld32(g.ld32(font + 0x28u) + g.ld16(charAt) * 4u);
                    t1 = sext(glyph);
                }
                if (glyph != 0 && savedFont == g.ld32(0x5C02A4u))
                {
                    // the alternative font: its advance and width over the scratch glyph (offset / height = size)
                    g.st8(kScratchGlyph + 6u, g.ld8(glyph + 6u));
                    g.st16(kScratchGlyph + 2u, g.ld16(glyph + 2u));
                    glyph = kScratchGlyph;
                    t1 = glyph;
                }
            }
        }
        if (lt_s(add_s(g.ldf(pen), g.ldf(limitAt)), x)) // past the width
            break;
        const uint32_t cur = g.ld16(charAt);
        if (cur == 0 || cur == 10)
            break;
        if (glyph != 0)
        {
            float advance = mul_s(cvtsw(static_cast<int16_t>(g.ld16(glyph + 2u))), stepX);
            const int8_t w = static_cast<int8_t>(g.ld8(glyph + 6u));
            if (w != 0) // a visible glyph: one quad
            {
                a3 = cur;
                const float qw = mul_s(cvtsw(w), stepX);
                const float qh = mul_s(cvtsw(static_cast<int8_t>(g.ld8(glyph + 7u))), stepY);
                const float x0 = add_s(x, mul_s(cvtsw(static_cast<int8_t>(g.ld8(glyph + 4u))), stepX));
                const float y0 = sub_s(penY, mul_s(cvtsw(static_cast<int8_t>(g.ld8(glyph + 5u))), stepY));
                const uint32_t fontRaster = g.ld32(font + 0x274u);
                float kern = 0.0f;
                if (g.ld32(font + 0x44u) != 0)
                {
                    const uint32_t bucket = font + ((cur + prev) & 0x3Fu) * 8u;
                    const uint32_t count = g.ld32(bucket + 0x60u);
                    a2 = sext(count);
                    uint32_t pair = g.ld32(bucket + 0x5Cu);
                    for (uint32_t i = 0; static_cast<int32_t>(count) > 0 && static_cast<int32_t>(i) < static_cast<int32_t>(count); pair += 6u)
                    {
                        ++i;
                        if (g.ld16(pair) == cur && g.ld16(pair + 2u) == prev)
                        {
                            kern = cvtsw(static_cast<int16_t>(g.ld16(pair + 4u)));
                            break;
                        }
                    }
                }
                const float x1 = add_s(x0, qw), y1 = add_s(y0, qh);
                advance = add_s(advance, mul_s(kern, stepX));
                if (fontRaster != 0 && raster != fontRaster)
                {
                    sync();
                    renderState(1, g.ld32(fontRaster)); // the raster
                    reload();
                    raster = g.ld32(font + 0x274u);
                }
                const uint32_t colour = g.ld32(font + 0x280u);
                g.st8(colour + 3u, g.ld8(g.ld32(font + 0x27Cu) + 3u)); // the font's alpha
                const float z = g.ldf(0x730FC8u + 0x18u);
                const uint32_t uv[4][2] = {{8, 0xC}, {8, 0x14}, {0x10, 0xC}, {0x10, 0x14}};
                const float xy[4][2] = {{x0, y0}, {x0, y1}, {x1, y0}, {add_s(x0, qw), add_s(y0, qh)}};
                for (uint32_t k = 0; k < 4; ++k) // x y z, u v, 1 / near, r g b a
                {
                    const uint32_t v = verts + k * 0x40u;
                    g.stf(v, xy[k][0]);
                    g.stf(v + 4u, xy[k][1]);
                    g.stf(v + 8u, z);
                    g.stf(v + 0x10u, g.ldf(glyph + uv[k][0]));
                    g.stf(v + 0x14u, g.ldf(glyph + uv[k][1]));
                    g.stf(v + 0x18u, recipZ);
                    for (uint32_t ch = 0; ch < 4; ++ch)
                        g.stf(v + 0x20u + ch * 4u, cvtsw(g.ld8(colour + ch)));
                }
                sync();
                call(rdram, ctx, runtime, g.ld32(kEngine + 0x20u), {4u, verts, 4u}); // Im2DRenderPrimitive
                reload();
            }
            x = add_s(x, advance);
        }
        prev = g.ld16(charAt);
    }
    if (text != 0 && g.ld8(text) == 0)
        text = 0;
    sync();
    renderState(10, 5);
    renderState(11, 5);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    for (int f = 20; f < 32; ++f)
        ctx->f[f] = g.ldf(frame.at(0x1B0u + static_cast<uint32_t>(f - 20) * 8u));
    ret(ctx, text);
}
} // namespace fn_00215088

// ===== 0x2157B8 FontDrawTextBox_2157B8 (was 002157b8_FontDrawTextBox_2157B8.cpp) =====
// 0x2157B8 FontDrawTextBox(font, text, rect, target, align, size f12): word-wraps text (16-bit characters: a low
// byte, and a high byte at font+0x264 masked by font+0x25C, font+0x260 apart) into the box rect {x, y, w, h}, line
// by line, and draws each line with 0x215088 (when target is not 0) aligned left (0), centred (1) or right (2).
// Widths are glyph advances times size / font height times 0.857 (0.643 with the global flag at [0x33830C]+0x198),
// plus kerning pairs (font+0x44, hashed by both characters at font+0x5C). Codes 1-4 take one argument: 1 colour,
// 2 nothing, 3 an icon glyph at scale 1, 4 the alternative font of 0x5C02A4 (when 0x5C02A8 is set). A line breaks
// after a space or '-', or (with 0x5C02AC set) between any two characters the line-breaking tables at 0x6A6530 /
// 0x6A6560 allow. Lines go 1.75 * size apart and stop when the box is full. Returns where the text stopped (0 at
// its end).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002157b8 {
PS2X_DECOMP(0x2157B8, FontDrawTextBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), rect = arg(ctx, 2), target = arg(ctx, 3), align = arg(ctx, 4);
    uint32_t text = arg(ctx, 1);
    const float size = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{16, 0xC0}, {17, 0xB0}, {18, 0xA0}, {20, 0x80}, {21, 0x70},
                             {22, 0x60}, {19, 0x90}, {23, 0x50}, {30, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    g.stf(frame.at(0xD0), ctx->f[20]);
    g.stf(frame.at(0xD8), ctx->f[21]);
    const uint32_t pen = frame.at(0), charAt = frame.at(0x20); // locals: the pen {x, y}, the current character
    constexpr uint32_t kGlobals = 0x33830Cu, kIconColour = 0x5C02A0u, kScratchGlyph = 0x702D40u;
    const auto smallScale = [&]() { return g.ld32(g.ld32(kGlobals) + 0x198u) != 0; };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };

    g.st16(charAt, 0u);
    const uint32_t height = g.ld16(g.ld32(font + 0x18u) + 4u);
    // PS2RECOMP-QUIRK: div.s / mul.s / add.s / sub.s / cvt.s.w / c.lt.s / c.eq.s with host float rules
    float f0 = div_s(size, cvtsw(static_cast<int32_t>(height)));
    const float scale = mul_s(f0, fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
    setReg(ctx, 9, height); // t1
    call(rdram, ctx, runtime, 0x3124F4u, {frame.at(0x10), 0u, 8u}); // memset
    g.stf(frame.at(0x10), g.ldf(rect));
    g.stf(frame.at(0x14), g.ldf(rect + 4u));
    g.stu64(pen, g.ldu64(frame.at(0x10)));
    g.st32(font + 0x270u, 0u);
    f0 = add_s(g.ldf(pen + 4u), size);
    g.stf(pen + 4u, f0);

    uint32_t prev = 0; // the previous character, for kerning
    if (text != 0)
    {
        for (;;) // one line
        {
            g.st32(font + 0x270u, g.ld32(font + 0x270u) + 1u);
            const uint32_t lineStart = text;
            float width = 0.0f, widthAtBreak = width;
            uint32_t breakAt = 0;
            const uint32_t savedFont = g.ld32(font + 0x278u), savedColour = g.ld32(font + 0x284u);
            // the registers the game's loop leaves in t0-t3 (seen by the draw call)
            uint32_t t0 = 0, t1 = 0, t2 = static_cast<uint32_t>(reg64(ctx, 10)), t3 = 0;
            for (;;) // one character
            {
                const uint32_t hiOff = g.ld32(font + 0x264u);
                float step = scale;
                t0 = g.ld8(font + 0x25Cu);
                t1 = 0;
                const auto readChar = [&](uint32_t p) { return g.ld8(p) | (g.ld8(p + hiOff) & t0) << 8; };
                const uint32_t c = readChar(text);
                g.st16(charAt, static_cast<uint16_t>(c));
                uint32_t glyph = 0;
                if (c == 0)
                    t3 = c;
                else
                {
                    const uint32_t stride = g.ld32(font + 0x260u);
                    t3 = c;
                    text += stride;
                    if (c == 10)
                        ;
                    else if (c < 5) // a control code and its argument
                    {
                        const uint32_t argument = (readChar(text) - 1u) & 0xFFFFu;
                        text += stride;
                        const uint32_t code = g.ld16(charAt);
                        if (code == 2)
                            g.st16(charAt, 0u);
                        else if (code == 1) // colour
                        {
                            const uint32_t colour = argument != 0 ? g.ld32(font + 0x50u) + argument * 4u : g.ld32(font + 0x27Cu);
                            g.st32(font + 0x280u, colour);
                            g.st32(font + 0x284u, colour);
                            t1 = 0;
                        }
                        else if (code == 3) // an icon, at scale 1
                        {
                            g.st32(font + 0x274u, g.ld32(font + 0x30u));
                            t1 = g.ld32(g.ld32(font + 0x3Cu) + argument * 4u);
                            g.st32(font + 0x280u, kIconColour);
                            step = mul_s(1.0f, fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
                        }
                        else if (code == 4 && g.ld32(0x5C02A8u) != 0) // the alternative font, or back
                        {
                            g.st32(font + 0x274u, g.ld32(0x5C02A4u));
                            if (argument == 0)
                                g.st32(font + 0x274u, g.ld32(font + 0x1Cu));
                            g.st32(font + 0x278u, g.ld32(font + 0x274u));
                        }
                        t3 = g.ld16(charAt);
                        glyph = t1;
                    }
                    else // a glyph
                    {
                        if (!(g.ld16(font + 0x2Cu) < c))
                            t1 = g.ld32(g.ld32(font + 0x28u) + c * 4u);
                        if (t1 != 0 && g.ld32(font + 0x274u) == g.ld32(0x5C02A4u))
                        {
                            // the alternative font: only its advance and kerning flag, in a scratch glyph
                            g.st8(kScratchGlyph + 6u, g.ld8(t1 + 6u));
                            g.st16(kScratchGlyph + 2u, g.ld16(t1 + 2u));
                            t1 = kScratchGlyph;
                        }
                        t3 = g.ld16(charAt);
                        glyph = t1;
                    }
                }
                const uint32_t ch = t3 & 0xFFFFu;
                if (ch == 0 || ch == 10)
                {
                    breakAt = text;
                    break;
                }
                f0 = g.ldf(rect + 8u);
                if (glyph != 0)
                {
                    bool breakable;
                    if (g.ld32(0x5C02ACu) == 0)
                        breakable = false;
                    else // line-breaking rules between this character and the next (control codes skipped)
                    {
                        t1 = g.ld32(font + 0x264u);
                        t0 = g.ld8(font + 0x25Cu);
                        uint32_t p = text;
                        const auto charAtP = [&](uint32_t q) { return g.ld8(q) | (g.ld8(q + t1) & t0) << 8; };
                        uint32_t next = charAtP(p);
                        t2 = g.ld16(charAt);
                        if (next - 1u < 4u)
                        {
                            const uint32_t stride = g.ld32(font + 0x260u);
                            p += stride;
                            do
                            {
                                p += stride;
                                next = charAtP(p);
                            } while (next - 1u < 4u);
                        }
                        breakable = true;
                        if (t2 - 0x30u < 0x4Bu) // '0'..'z'
                            breakable = false;
                        else
                        {
                            for (uint32_t q = 0x6A6530u; g.ld16(q) != 0; q += 2u) // may not start a line
                                if (next == g.ld16(q))
                                    breakable = false;
                            if (breakable)
                                for (uint32_t q = 0x6A6560u; g.ld16(q) != 0; q += 2u) // may not end a line
                                    if (t2 == g.ld16(q))
                                        breakable = false;
                        }
                    }
                    if (breakable || ch == 0x20u || ch == 0x2Du) // a break after this character
                    {
                        breakAt = text;
                        widthAtBreak = width;
                    }
                }
                if (lt_s(f0, width)) // past the box's width: back to the break
                {
                    if (breakAt != 0)
                    {
                        width = widthAtBreak;
                        text = breakAt;
                    }
                    break;
                }
                const uint32_t cur = g.ld16(charAt);
                if (glyph != 0)
                {
                    f0 = cvtsw(static_cast<int16_t>(g.ld16(glyph + 2u)));
                    float advance = mul_s(f0, step);
                    if (static_cast<int8_t>(g.ld8(glyph + 6u)) != 0)
                    {
                        t0 = cur;
                        float kern = 0.0f;
                        if (g.ld32(font + 0x44u) != 0)
                        {
                            const uint32_t bucket = font + ((cur + prev) & 0x3Fu) * 8u;
                            const uint32_t count = g.ld32(bucket + 0x60u);
                            uint32_t pair = g.ld32(bucket + 0x5Cu);
                            for (uint32_t i = 0; lt(0u, count) && lt(i, count); pair += 6u)
                            {
                                ++i;
                                if (g.ld16(pair) == cur && g.ld16(pair + 2u) == prev)
                                {
                                    kern = cvtsw(static_cast<int16_t>(g.ld16(pair + 4u)));
                                    break;
                                }
                            }
                        }
                        f0 = mul_s(kern, step);
                        advance = add_s(advance, f0);
                    }
                    width = add_s(width, advance);
                }
                prev = cur;
                if (text == 0)
                    break;
            }

            // where the line starts
            if (align == 1)
            {
                f0 = mul_s(sub_s(g.ldf(rect + 8u), width), 0.5f);
                g.stf(pen, add_s(g.ldf(rect), f0));
            }
            else if (lt(align, 2u))
                g.stf(pen, f0 = g.ldf(rect));
            else if (align == 2)
            {
                f0 = sub_s(g.ldf(rect + 8u), width);
                g.stf(pen, add_s(g.ldf(rect), f0));
            }
            else
                g.stf(pen, f0 = g.ldf(rect));
            if (target != 0)
            {
                g.st32(font + 0x278u, savedFont);
                g.st32(font + 0x284u, savedColour);
                setReg(ctx, 8, t0);
                setReg(ctx, 9, t1);
                setReg(ctx, 10, t2);
                setReg(ctx, 11, t3);
                ctx->f[12] = add_s(width, fbits(0x3A83126Fu));
                ctx->f[13] = size;
                call(rdram, ctx, runtime, 0x215088u, {font, lineStart, pen, target}); // draw the line
                f0 = ctx->f[0];
            }
            if (g.ld16(charAt) == 0)
                break;
            text = breakAt;
            f0 = mul_s(size, 1.75f);
            const float y = add_s(g.ldf(pen + 4u), f0);
            g.stf(pen + 4u, y);
            const float h = g.ldf(rect + 0xCu);
            if (!eq_s(h, 0.0f))
            {
                f0 = add_s(g.ldf(rect + 4u), h);
                if (lt_s(f0, y)) // the box is full
                    break;
            }
            if (text == 0)
                break;
        }
    }
    uint32_t result = text;
    if (text != 0 && g.ld8(text) == 0)
        result = 0;
    ctx->f[0] = f0;
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    ctx->f[20] = g.ldf(frame.at(0xD0));
    ctx->f[21] = g.ldf(frame.at(0xD8));
    ret(ctx, result);
}
} // namespace fn_002157b8

// ===== 0x215DD8 MeasureTextWidth_215DD8 (was 00215dd8_MeasureTextWidth_215DD8.cpp) =====
// 0x215DD8 MeasureTextWidth(font, text, scale f12, limit f13): adds up the advance of each character of a 1- or
// 2-byte text (+0x260 stride, +0x264 offset of the second byte, +0x25C its mask) at scale / the font's size
// (+0x18: +4), times 0.857 (0.643 when the settings at 0x33830C have +0x198 set), with pair kerning (+0x44 on:
// 64 buckets of (pair list, count) from +0x5C, entries next / previous / signed amount). Codes: 0 ends, 10 and 1
// (colour select: +0x280 / +0x284 from +0x50 or +0x27C) only check the limit, 2 ends, 3 switches to a picture
// glyph (from +0x3C, at the fixed scale), 4 sets the palette (+0x274 / +0x278 from 0x5C02A4 / +0x1C). Glyphs
// come from +0x28 (count +0x2C; +2 advance, +6 kind, copied to 0x702D40 for palette 0x5C02A4). Stops once the
// width passes a non-zero limit. Returns the width in f0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00215dd8 {
PS2X_DECOMP(0x215DD8, MeasureTextWidth, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0);
    uint32_t text = arg(ctx, 1);
    const float limit = ctx->f[13];
    const Frame frame(ctx, 0x10);
    const uint32_t codeSlot = frame.at(0);
    const uint32_t settingsPtr = 0x33830Cu, glyphCopy = 0x702D40u;
    const float k0 = fbits(0x3F5B6DB7u), k1 = fbits(0x3F24924Au); // 0.857, 0.643

    // PS2RECOMP-QUIRK: float math (cvt.s.w / div.s / mul.s / add.s) and compares (c.eq.s / c.lt.s) round and
    // compare by host IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const uint32_t size = g.ld16(g.ld32(font + 0x18u) + 4u);
    uint64_t v0 = size;
    const bool small = g.ld32(g.ld32(settingsPtr) + 0x198u) != 0;
    float scale = div_s(ctx->f[12], cvtsw(static_cast<int32_t>(size)));
    scale = mul_s(scale, small ? k1 : k0);
    ctx->f[12] = scale;
    float width = 0.0f;
    const auto finish = [&]() {
        ctx->f[0] = width;
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    if (text == 0)
        return finish();

    uint32_t prev = 0;
    for (;;)
    {
        const uint32_t second = g.ld32(font + 0x264u);
        float step = scale;
        const uint32_t mask = g.ld8(font + 0x25Cu);
        uint32_t glyph = 0;
        v0 = sext(text + second);
        const uint32_t code = g.ld8(text) | ((g.ld8(text + second) & mask) << 8);
        g.st16(codeSlot, static_cast<uint16_t>(code));
        if (code == 0)
            return finish();
        const uint32_t stride = g.ld32(font + 0x260u);
        text += stride;
        if (code == 10)
            v0 = 10;
        else if (code < 5)
        {
            v0 = sext(text + second);
            const uint32_t param = g.ld8(text) | ((g.ld8(text + second) & mask) << 8);
            text += stride;
            v0 = sext(param - 1u);
            const uint32_t arg = (param - 1u) & 0xFFFFu;
            if (code == 2)
            {
                g.st16(codeSlot, 0);
                return finish();
            }
            if (code == 1)
            {
                v0 = sext(arg << 2);
                uint32_t colour;
                if (arg == 0)
                {
                    colour = g.ld32(font + 0x27Cu);
                    v0 = sext(colour);
                }
                else
                    colour = g.ld32(font + 0x50u) + (arg << 2);
                g.st32(font + 0x280u, colour);
                g.st32(font + 0x284u, colour);
            }
            else if (code == 3)
            {
                g.st32(font + 0x274u, g.ld32(font + 0x30u));
                glyph = g.ld32(g.ld32(font + 0x3Cu) + (arg << 2));
                g.st32(font + 0x280u, 0x5C02A0u);
                const uint32_t settings = g.ld32(settingsPtr);
                v0 = sext(settings);
                const uint32_t flag = g.ld32(settings + 0x198u);
                step = mul_s(1.0f, flag == 0 ? k0 : k1);
            }
            else // code 4
            {
                v0 = sext(g.ld32(0x5C02A4u));
                if (g.ld32(0x5C02A8u) != 0)
                {
                    g.st32(font + 0x274u, g.ld32(0x5C02A4u));
                    if (arg == 0)
                        g.st32(font + 0x274u, g.ld32(font + 0x1Cu));
                    v0 = sext(g.ld32(font + 0x274u));
                    g.st32(font + 0x278u, g.ld32(font + 0x274u));
                }
            }
        }
        else
        {
            v0 = sext(g.ld32(0x5C02A4u));
            if (!(g.ld16(font + 0x2Cu) < code))
            {
                glyph = g.ld32(g.ld32(font + 0x28u) + (code << 2));
                if (glyph != 0 && g.ld32(font + 0x274u) == g.ld32(0x5C02A4u))
                {
                    const uint32_t kind = g.ld8(glyph + 6u);
                    v0 = kind;
                    g.st8(glyphCopy + 6u, static_cast<uint8_t>(kind));
                    const uint32_t adv = g.ld16(glyph + 2u);
                    glyph = glyphCopy;
                    g.st16(glyphCopy + 2u, static_cast<uint16_t>(adv));
                }
            }
        }

        const uint32_t now = g.ld16(codeSlot);
        if (now == 0)
            return finish();
        if (glyph != 0)
        {
            const uint32_t adv = g.ld16(glyph + 2u);
            float kern = 0.0f;
            if (g.ld32(font + 0x44u) != 0)
            {
                const uint32_t bucket = font + (((now + prev) & 0x3Fu) << 3);
                const int32_t n = static_cast<int32_t>(g.ld32(bucket + 0x60u));
                uint32_t e = g.ld32(bucket + 0x5Cu);
                for (int32_t i = 0; i < n; ++i, e += 6u)
                    if (g.ld16(e) == now && g.ld16(e + 2u) == prev)
                    {
                        kern = cvtsw(static_cast<int16_t>(g.ld16(e + 4u)));
                        break;
                    }
            }
            const int32_t a = static_cast<int16_t>(static_cast<uint16_t>(adv));
            v0 = sext(static_cast<uint32_t>(a));
            width = add_s(width, mul_s(add_s(cvtsw(a), kern), step));
        }
        if (!eq_s(limit, 0.0f) && lt_s(limit, width))
            return finish();
        if (text == 0)
            return finish();
        prev = g.ld16(codeSlot);
    }
}
} // namespace fn_00215dd8

// ===== 0x216108 FontMeasureTextBox_216108 (was 00216108_FontMeasureTextBox_216108.cpp) =====
// 0x216108 FontMeasureTextBox(font, text, width*, height*, size f12, box width f13): the measuring half of
// FontDrawTextBox (0x2157B8). Makes sure the glyphs are cached (0x216C70), then word-wraps the text (16-bit
// characters: a low byte, and a high byte at font+0x264 masked by font+0x25C, font+0x260 apart) at the box width:
// *width becomes the widest line and *height grows 1.75 * size per line. Widths are glyph advances times size / font
// height times 0.857 (0.643 with the global flag at [0x33830C]+0x198), plus kerning pairs (font+0x44, hashed by both
// characters at font+0x5C). Codes 1-4 take one argument: 1 colour, 2 ends the text, 3 an icon glyph at scale 1,
// 4 the alternative font of 0x5C02A4 (when 0x5C02A8 is set). A line may break after a space or '-', or (with
// 0x5C02AC set) between any two characters the line-breaking tables at 0x6A6530 / 0x6A6560 allow and anywhere once
// the line has width. Unlike drawing, a character is added before the width is checked. The font and colour the
// codes changed are put back. Leaves v0 = the last character read and f0 = 1.75 * size, as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00216108 {
PS2X_DECOMP(0x216108, FontMeasureTextBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), widthOut = arg(ctx, 2), heightOut = arg(ctx, 3);
    uint32_t text = arg(ctx, 1);
    const float size = ctx->f[12], boxWidth = ctx->f[13];
    const Frame frame(ctx, 0xC0);
    const int saves[9][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50},
                             {21, 0x40}, {22, 0x30}, {23, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xB0), ctx->f[22]);
    g.stf(frame.at(0xA0), ctx->f[20]);
    g.stf(frame.at(0xA8), ctx->f[21]);
    const uint32_t charAt = frame.at(0); // the current character
    constexpr uint32_t kGlobals = 0x33830Cu, kIconColour = 0x5C02A0u, kScratchGlyph = 0x702D40u;
    const auto smallScale = [&]() { return g.ld32(g.ld32(kGlobals) + 0x198u) != 0; };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    const auto finish = [&](uint32_t v0, float f0) {
        ctx->f[0] = f0;
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[22] = g.ldf(frame.at(0xB0));
        ctx->f[21] = g.ldf(frame.at(0xA8));
        ctx->f[20] = g.ldf(frame.at(0xA0));
        ret(ctx, v0);
    };

    g.st16(charAt, 0u);
    const uint32_t height = g.ld16(g.ld32(font + 0x18u) + 4u);
    // PS2RECOMP-QUIRK: div.s / mul.s / add.s / cvt.s.w / c.lt.s / c.le.s / c.eq.s with host float rules
    const float scale = mul_s(div_s(size, cvtsw(static_cast<int32_t>(height))),
                              fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
    g.st32(widthOut, 0u);
    g.st32(heightOut, 0u);
    setReg(ctx, 8, height); // t0
    call(rdram, ctx, runtime, 0x216C70u, {}); // cache the glyphs (font, text)
    const uint32_t cacheResult = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t savedFont = g.ld32(font + 0x278u), savedColour = g.ld32(font + 0x284u);
    if (le_s(boxWidth, 0.0f))
        return finish(cacheResult, 0.0f);
    if (text == 0)
    {
        g.st32(font + 0x284u, savedColour);
        g.st32(font + 0x278u, savedFont);
        return finish(cacheResult, 0.0f);
    }

    uint32_t prev = 0; // the previous character, for kerning
    float f0 = 0.0f;
    for (;;) // one line
    {
        float width = 0.0f, widthAtBreak = width;
        uint32_t breakAt = 0;
        for (;;) // one character
        {
            if (g.ld32(0x5C02ACu) != 0 && !eq_s(width, 0.0f)) // break anywhere once the line has width
            {
                breakAt = text;
                widthAtBreak = width;
            }
            const uint32_t hiOff = g.ld32(font + 0x264u);
            float step = scale;
            const uint32_t hiMask = g.ld8(font + 0x25Cu);
            const auto readChar = [&](uint32_t p) { return g.ld8(p) | (g.ld8(p + hiOff) & hiMask) << 8; };
            const uint32_t c = readChar(text);
            g.st16(charAt, static_cast<uint16_t>(c));
            uint32_t glyph = 0, ch = c;
            if (c != 0)
            {
                const uint32_t stride = g.ld32(font + 0x260u);
                text += stride;
                if (c == 10)
                    ;
                else if (c < 5) // a control code and its argument
                {
                    const uint32_t argument = (readChar(text) - 1u) & 0xFFFFu;
                    text += stride;
                    const uint32_t code = g.ld16(charAt);
                    if (code == 2)
                        g.st16(charAt, 0u);
                    else if (code == 1) // colour
                    {
                        const uint32_t colour =
                            argument != 0 ? g.ld32(font + 0x50u) + argument * 4u : g.ld32(font + 0x27Cu);
                        g.st32(font + 0x280u, colour);
                        g.st32(font + 0x284u, colour);
                    }
                    else if (code == 3) // an icon, at scale 1
                    {
                        g.st32(font + 0x274u, g.ld32(font + 0x30u));
                        glyph = g.ld32(g.ld32(font + 0x3Cu) + argument * 4u);
                        g.st32(font + 0x280u, kIconColour);
                        step = mul_s(1.0f, fbits(smallScale() ? 0x3F24924Au : 0x3F5B6DB7u));
                    }
                    else if (code == 4 && g.ld32(0x5C02A8u) != 0) // the alternative font, or back
                    {
                        g.st32(font + 0x274u, g.ld32(0x5C02A4u));
                        if (argument == 0)
                            g.st32(font + 0x274u, g.ld32(font + 0x1Cu));
                        g.st32(font + 0x278u, g.ld32(font + 0x274u));
                    }
                    ch = g.ld16(charAt);
                }
                else // a glyph
                {
                    if (!(g.ld16(font + 0x2Cu) < c))
                        glyph = g.ld32(g.ld32(font + 0x28u) + c * 4u);
                    if (glyph != 0 && g.ld32(font + 0x274u) == g.ld32(0x5C02A4u))
                    {
                        // the alternative font: only its advance and kerning flag, in a scratch glyph
                        g.st8(kScratchGlyph + 6u, g.ld8(glyph + 6u));
                        g.st16(kScratchGlyph + 2u, g.ld16(glyph + 2u));
                        glyph = kScratchGlyph;
                    }
                    ch = g.ld16(charAt);
                }
            }
            ch &= 0xFFFFu;
            if (ch == 0 || ch == 10) // the end of the text or line
            {
                breakAt = text;
                break;
            }
            if (glyph != 0)
            {
                bool breakable = false;
                if (g.ld32(0x5C02ACu) != 0) // line-breaking rules between this character and the next
                {
                    uint32_t p = text;
                    uint32_t next = readChar(p);
                    const uint32_t cur = g.ld16(charAt);
                    if (next - 1u < 4u) // skip control codes and their arguments
                    {
                        const uint32_t stride = g.ld32(font + 0x260u);
                        p += stride;
                        for (;;)
                        {
                            p += stride;
                            next = readChar(p);
                            if (!(next - 1u < 4u))
                                break;
                            p += stride;
                        }
                    }
                    breakable = true;
                    if (cur - 0x30u < 0x4Bu) // '0'..'z'
                        breakable = false;
                    else
                    {
                        for (uint32_t q = 0x6A6530u; breakable && g.ld16(q) != 0; q += 2u) // may not start a line
                            if (next == g.ld16(q))
                                breakable = false;
                        for (uint32_t q = 0x6A6560u; breakable && g.ld16(q) != 0; q += 2u) // may not end a line
                            if (cur == g.ld16(q))
                                breakable = false;
                    }
                }
                if (breakable || ch == 0x20u || ch == 0x2Du) // a break after this character
                {
                    breakAt = text;
                    widthAtBreak = width;
                }
                f0 = cvtsw(static_cast<int16_t>(g.ld16(glyph + 2u)));
                float advance = mul_s(f0, step);
                if (static_cast<int8_t>(g.ld8(glyph + 6u)) != 0)
                {
                    const uint32_t cur = g.ld16(charAt);
                    float kern = 0.0f;
                    if (g.ld32(font + 0x44u) != 0)
                    {
                        const uint32_t bucket = font + ((cur + prev) & 0x3Fu) * 8u;
                        const uint32_t count = g.ld32(bucket + 0x60u);
                        uint32_t pair = g.ld32(bucket + 0x5Cu);
                        for (uint32_t i = 0; lt(0u, count) && lt(i, count); pair += 6u)
                        {
                            ++i;
                            if (g.ld16(pair) == cur && g.ld16(pair + 2u) == prev)
                            {
                                kern = cvtsw(static_cast<int16_t>(g.ld16(pair + 4u)));
                                break;
                            }
                        }
                    }
                    f0 = mul_s(kern, step);
                    advance = add_s(advance, f0);
                }
                width = add_s(width, advance);
            }
            if (lt_s(boxWidth, width)) // past the box's width: back to the break
            {
                if (breakAt != 0)
                    width = widthAtBreak;
                break;
            }
            prev = g.ld16(charAt);
            if (text == 0)
                break;
        }

        f0 = g.ldf(widthOut);
        if (lt_s(f0, width))
            g.stf(widthOut, width);
        f0 = mul_s(size, fbits(0x3FE00000u)); // 1.75
        g.stf(heightOut, add_s(g.ldf(heightOut), f0));
        const uint32_t last = g.ld16(charAt);
        if (last != 0)
            text = breakAt;
        if (last == 0 || text == 0)
        {
            g.st32(font + 0x284u, savedColour);
            g.st32(font + 0x278u, savedFont);
            return finish(last, f0);
        }
    }
}
} // namespace fn_00216108

// ===== 0x216678 FontInitGlyphCache_216678 (was 00216678_FontInitGlyphCache_216678.cpp) =====
// 0x216678 FontInitGlyphCache(font): sets up a font's glyph cache. A 12-byte block (0x2023C0) takes the glyph
// count; the code map (0x202490) is sized by the largest code among the font's entries and cleared. The cache page
// is a raster of the screen size at 0x5C02B0 / 0x5C02B4 (cleared through RwRasterLock) with a 16-grey palette
// (entry n = 0x11 n, alpha 0xFF), turned into a texture. The page is cut into cells of the font's cell size: 24-byte
// cells (UVs as fractions of the page) and 20-byte slots (x, y, the cell, a link to the next slot, the last one
// ending the list). Finally the first 0x18 bytes are cleared and the size words set to 0x20 / 8.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00216678 {
PS2X_DECOMP(0x216678, FontInitGlyphCache, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t font64 = reg64(ctx, 4);
    const uint32_t font = static_cast<uint32_t>(font64);
    const Frame frame(ctx, 0x80);
    const int saves[7][2] = {{17, 0x60}, {21, 0x20}, {22, 0x10}, {16, 0x70}, {18, 0x50}, {19, 0x40}, {20, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t pageWidth = 0x5C02B0u, pageHeight = 0x5C02B4u;
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    const uint32_t info = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t header = g.ld32(font + 0x54u);
    g.st32(font + 0x20u, info);
    g.st16(info + 8u, g.ld16(header + 8u));
    g.st16(font + 0x2Cu, g.ld16(header + 8u)); // the largest code, starting from the glyph count
    if (g.ld16(header + 8u) != 0)
    {
        uint32_t entry = g.ld32(font + 0x58u);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld16(header + 8u)); ++i, entry += 0x10u)
        {
            uint32_t code = g.ld16(entry);
            if (code < g.ld16(font + 0x2Cu))
                code = g.ld16(font + 0x2Cu);
            g.st16(font + 0x2Cu, static_cast<uint16_t>(code));
        }
        setReg(ctx, 7, header);
    }
    call(rdram, ctx, runtime, 0x202490u, {(g.ld16(font + 0x2Cu) + 1u) << 2, 2u}); // the code map
    const uint32_t codeMap = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(font + 0x28u, codeMap);
    call(rdram, ctx, runtime, 0x3124F4u, {codeMap, 0u, (g.ld16(font + 0x2Cu) + 1u) << 2}); // memset

    // the cache page
    const int32_t pageW = cvtws(g.ldf(pageWidth)), pageH = cvtws(g.ldf(pageHeight));
    ctx->f[2] = std::bit_cast<float>(static_cast<uint32_t>(pageW));
    ctx->f[0] = std::bit_cast<float>(static_cast<uint32_t>(pageH));
    call(rdram, ctx, runtime, 0x2286C0u, {static_cast<uint32_t>(pageW), static_cast<uint32_t>(pageH), 4u, 0x4504u});
    const uint64_t raster64 = reg64(ctx, 2);
    g.st32(font + 0x290u, static_cast<uint32_t>(raster64));
    setReg64(ctx, 4, raster64);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 1u);
    call(rdram, ctx, runtime, 0x2287C8u, {}); // RwRasterLock(raster, 0, write)
    const uint64_t pixels64 = reg64(ctx, 2);
    const int32_t height = cvtws(g.ldf(pageHeight));
    ctx->f[1] = std::bit_cast<float>(static_cast<uint32_t>(height));
    const uint32_t bytes = mult(static_cast<uint32_t>(height), g.ld32(g.ld32(font + 0x290u) + 0x18u));
    setReg64(ctx, 4, pixels64);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // clear the page
    call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(font + 0x290u)}); // RwRasterUnlock
    call(rdram, ctx, runtime, 0x2284C0u, {g.ld32(font + 0x290u), 1u}); // RwRasterLockPalette
    const uint32_t palette = static_cast<uint32_t>(reg64(ctx, 2));
    if (palette != 0)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {palette, 0u, 0x40u});
        uint32_t grey = 0x11u;
        for (uint32_t e = palette + 4u; e < palette + 0x40u; e += 4u, grey += 0x11u)
        {
            g.st8(e + 2u, static_cast<uint8_t>(grey));
            g.st8(e + 1u, static_cast<uint8_t>(grey));
            g.st8(e, static_cast<uint8_t>(grey));
            g.st8(e + 3u, 0xFFu);
        }
        setReg(ctx, 5, 0xFFu); // a1 still holds the alpha
        call(rdram, ctx, runtime, 0x228340u, {g.ld32(font + 0x290u)}); // RwRasterUnlockPalette
    }
    else
        setReg(ctx, 5, 0u);
    call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(font + 0x290u)}); // RwTextureCreate
    g.st32(font + 0x1Cu, static_cast<uint32_t>(reg64(ctx, 2)));

    // cells and slots
    const uint32_t cellW = g.ld16(g.ld32(font + 0x54u) + 0xAu), cellH = g.ld16(g.ld32(font + 0x54u) + 0xCu);
    // PS2RECOMP-QUIRK: float math (div.s / mul.s, cvt.w.s, cvt.s.w) rounds to nearest IEEE here; the EE FPU chops
    // and has no NaN / Inf / denormals
    const float rowsF = div_s(g.ldf(pageHeight), cvtsw(static_cast<int32_t>(cellH)));
    const float colsF = div_s(g.ldf(pageWidth), cvtsw(static_cast<int32_t>(cellW)));
    const int32_t rows = cvtws(rowsF), cols = cvtws(colsF);
    ctx->f[1] = std::bit_cast<float>(static_cast<uint32_t>(rows));
    ctx->f[0] = std::bit_cast<float>(static_cast<uint32_t>(cols));
    const uint32_t count = mult(static_cast<uint32_t>(cols), static_cast<uint32_t>(rows));
    const uint32_t cellBytes = mult(count, 0x18u);
    call(rdram, ctx, runtime, 0x202490u, {cellBytes, 2u});
    const uint32_t cells0 = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(font + 0x24u, cells0);
    call(rdram, ctx, runtime, 0x3124F4u, {cells0, 0u, cellBytes});
    call(rdram, ctx, runtime, 0x202490u, {mult(count, 0x14u), 2u});
    g.st32(font + 0x288u, static_cast<uint32_t>(reg64(ctx, 2)));
    g.st32(font + 0x28Cu, 0u);
    const float invW = div_s(1.0f, g.ldf(pageWidth)), invH = div_s(1.0f, g.ldf(pageHeight));
    ctx->f[3] = invW;
    ctx->f[2] = invH;

    uint32_t n = 0; // cells so far
    int32_t row = 0;
    for (; row < rows; ++row)
    {
        setReg(ctx, 10, 0u);
        if (cols <= 0)
            continue;
        uint32_t cellOff = mult(n, 0x18u), slotOff = mult(n, 0x14u), nextOff = n * 0x14u + 0x14u;
        for (int32_t col = 0; col < cols; ++col, ++n, cellOff += 0x18u, slotOff += 0x14u, nextOff += 0x14u)
        {
            const uint32_t slot = g.ld32(font + 0x288u) + slotOff;
            g.st16(slot, 0u);
            g.st32(g.ld32(font + 0x288u) + slotOff + 8u, g.ld32(font + 0x24u) + cellOff);
            g.st16(g.ld32(font + 0x288u) + slotOff + 2u,
                   static_cast<uint16_t>(mult(g.ld16(g.ld32(font + 0x54u) + 0xAu), static_cast<uint32_t>(col))));
            g.st16(g.ld32(font + 0x288u) + slotOff + 4u,
                   static_cast<uint16_t>(mult(g.ld16(g.ld32(font + 0x54u) + 0xCu), static_cast<uint32_t>(row))));
            g.st32(g.ld32(font + 0x288u) + slotOff + 0x10u, g.ld32(font + 0x288u) + nextOff); // next slot
            const uint32_t cell = g.ld32(font + 0x24u) + cellOff;
            g.st16(cell, 0u);
            g.st8(g.ld32(font + 0x24u) + cellOff + 6u, 0u);
            g.st8(g.ld32(font + 0x24u) + cellOff + 7u, 0u);
            g.stf(g.ld32(font + 0x24u) + cellOff + 8u,
                  mul_s(cvtsw(static_cast<int32_t>(g.ld16(g.ld32(font + 0x288u) + slotOff + 2u))), invW));
            g.stf(g.ld32(font + 0x24u) + cellOff + 0xCu,
                  mul_s(cvtsw(static_cast<int32_t>(g.ld16(g.ld32(font + 0x288u) + slotOff + 4u))), invH));
            g.st32(g.ld32(font + 0x24u) + cellOff + 0x10u, 0u);
            g.st32(g.ld32(font + 0x24u) + cellOff + 0x14u, 0u);
            setReg(ctx, 6, col + 1 < cols ? 1u : 0u);
            setReg(ctx, 7, nextOff + 0x14u);
            setReg(ctx, 8, cellOff + 0x18u);
            setReg(ctx, 9, slotOff + 0x14u);
        }
    }
    setReg(ctx, 11, static_cast<uint32_t>(rows > 0 ? rows : 0));
    if (rows > 0)
        setReg(ctx, 10, 0u);

    const uint32_t lastNext = g.ld32(font + 0x288u) + mult(count, 0x14u) - 4u;
    g.st32(lastNext, 0u); // the last slot ends the list
    g.st32(g.ld32(font + 0x28u) + 0x80u, font);
    setReg64(ctx, 4, font64);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x18u);
    call(rdram, ctx, runtime, 0x3124F4u, {});
    g.st16(font + 2u, 8u);
    g.st16(font, 0x20u);
    ret(ctx, 8u);
}
} // namespace fn_00216678

// ===== 0x216A80 UnpackGlyph_216A80 (was 00216a80_UnpackGlyph_216A80.cpp) =====
// 0x216A80 UnpackGlyph(font, glyph): places a glyph's metrics and unpacks its run-length bitmap into the font's
// raster. The info (+8) gets its drawing offsets (+0x10 / +0x14): its origin (+8 / +0xC) plus its signed byte
// bearings (+6 / +7) over the global scales 0x5C02B0 / 0x5C02B4. The bitmap (+0xC: width +6, data +8, length +0xC)
// is a run per signed byte (negative: the next byte 1-128 times; otherwise that many literal bytes), written at
// half of (x +2 + y +4 * the integer x scale) into the raster pixels (+0x294) in rows of width / 2 bytes (stride
// raster +0x18). The glyph is then appended to the font's list (+0x288, linked through +0x10). Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00216a80 {
PS2X_DECOMP(0x216A80, UnpackGlyph, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), glyph = arg(ctx, 1);

    // PS2RECOMP-QUIRK: float math (div.s / mul.s / add.s / cvt.s.w / cvt.w.s) rounds by host IEEE rules here; the
    // EE FPU chops and has no NaN / infinity / denormals.
    const float one = fbits(0x3F800000u);
    const uint32_t info = g.ld32(glyph + 8u);
    const float bx = cvtsw(static_cast<int8_t>(g.ld8(info + 6u)));
    const float by = cvtsw(static_cast<int8_t>(g.ld8(info + 7u)));
    g.stf(info + 0x10u, add_s(g.ldf(info + 8u), mul_s(div_s(one, g.ldf(0x5C02B0u)), bx)));
    g.stf(info + 0x14u, add_s(g.ldf(info + 0xCu), mul_s(div_s(one, g.ldf(0x5C02B4u)), by)));
    const float scaleX = g.ldf(0x5C02B0u);
    ctx->f[0] = scaleX;
    const int32_t scaleInt = cvtws(scaleX);

    const uint32_t bitmap = g.ld32(glyph + 0xCu);
    const int64_t yRow = static_cast<int64_t>(static_cast<int32_t>(g.ld16(glyph + 4u))) * scaleInt; // mult
    ctx->lo = sext(static_cast<uint32_t>(yRow));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(yRow) >> 32));
    const uint32_t rowBytes = g.ld8(bitmap + 6u) >> 1;
    const uint32_t skip = g.ld32(g.ld32(font + 0x290u) + 0x18u) - rowBytes; // raster stride less a row
    uint32_t src = g.ld32(bitmap + 8u);
    const uint32_t end = src + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(bitmap + 0xCu))));
    const int32_t at = static_cast<int32_t>(g.ld16(glyph + 2u) + static_cast<uint32_t>(yRow));
    uint32_t dst = g.ld32(font + 0x294u) + static_cast<uint32_t>(at / 2);
    uint32_t left = rowBytes;
    const auto put = [&](uint8_t b) {
        g.st8(dst++, b);
        if (--left == 0)
        {
            dst += skip;
            left = rowBytes;
        }
    };
    while (src != end)
    {
        const int8_t run = static_cast<int8_t>(g.ld8(src++));
        if (run < 0)
        {
            const uint8_t b = g.ld8(src++);
            const int8_t n1 = static_cast<int8_t>(-run - 1); // count less one, as a byte
            if (n1 == -1)
                continue;
            for (int32_t k = 0; k <= static_cast<uint8_t>(n1); ++k)
                put(b);
        }
        else
        {
            const int8_t n1 = static_cast<int8_t>(run - 1);
            if (n1 == -1)
                continue;
            for (int32_t k = 0; k <= n1; ++k)
                put(g.ld8(src++));
        }
    }

    const uint32_t head = g.ld32(font + 0x288u);
    if (head == 0)
        g.st32(font + 0x288u, glyph);
    else
    {
        uint32_t last = head;
        while (g.ld32(last + 0x10u) != 0)
            last = g.ld32(last + 0x10u);
        g.st32(last + 0x10u, glyph);
    }
    g.st32(glyph + 0x10u, 0u);
    ret(ctx, 0u);
}
} // namespace fn_00216a80

// ===== 0x216C70 CacheGlyphs (was 00216c70_CacheGlyphs.cpp) =====
// 0x216C70 CacheGlyphs(font, text): makes sure every character of text has a glyph slot. Characters are read with the
// font's step (+0x260 bytes; the high byte at +0x264 further, masked by the byte at +0x25C). Codes below 5 are control
// codes (skipped with a double step), below 0x21 need nothing; a code with no slot (table at +0x28, by code) takes one
// from the free list +0x288 (moved to the used list +0x28C; the code it had before loses its table entry) and fills its
// data (slot->+8) from the font's glyph entry for the code (+0x58, 16 bytes each, count u16 at (+0x54)->+8; none: the
// data reads from address 0). Returns 1 if every character already had a slot, else 0.
#include "ps2x_decomp.h"
namespace fn_00216c70 {
PS2X_DECOMP(0x216C70, CacheGlyphs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0);
    uint32_t text = arg(ctx, 1), result = 1;
    while (text != 0)
    {
        const uint32_t hi = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(text + g.ld32(font + 0x264)))) &
                            g.ld8(font + 0x25C);
        const uint32_t code = g.ld8(text) | (hi << 8);
        if (code == 0)
            break;
        if (code < 5)
        {
            const uint32_t step = g.ld32(font + 0x260);
            text += step + step;
            continue;
        }
        if (code >= 0x21)
        {
            const uint32_t table = g.ld32(font + 0x28);
            if (g.ld32(table + code * 4) == 0)
            {
                const uint32_t slot = g.ld32(font + 0x288);
                if (slot != 0)
                {
                    g.st32(table + g.ld16(slot) * 4, 0);
                    const uint32_t used = g.ld32(font + 0x28C);
                    g.st32(font + 0x288, g.ld32(g.ld32(font + 0x288) + 0x10));
                    g.st32(slot + 0x10, used);
                    g.st32(font + 0x28C, slot);
                    g.st16(slot, static_cast<uint16_t>(code));
                    g.st32(g.ld32(font + 0x28) + code * 4, g.ld32(slot + 8));
                    const uint32_t count = g.ld16(g.ld32(font + 0x54) + 8);
                    uint32_t e = g.ld32(font + 0x58), entry = 0;
                    for (uint32_t i = 0; i < count; ++i, e += 16)
                        if (g.ld16(e) == code)
                        {
                            entry = e;
                            break;
                        }
                    const uint32_t data = g.ld32(slot + 8);
                    g.st32(slot + 0xC, entry);
                    g.st16(data, static_cast<uint16_t>(code));
                    const uint32_t f0 = g.ld32(data + 8);
                    g.st8(data + 6, g.ld8(entry + 6));
                    const uint32_t f1 = g.ld32(data + 0xC);
                    g.st8(data + 7, g.ld8(entry + 7));
                    g.st32(data + 0x10, f0);
                    g.st32(data + 0x14, f1);
                    g.st16(data + 2, g.ld16(entry + 2));
                    g.st8(data + 4, g.ld8(entry + 4));
                    g.st8(data + 5, static_cast<uint8_t>(-g.ld8(entry + 5)));
                    std::memcpy(&ctx->f[0], &f0, 4);
                    std::memcpy(&ctx->f[1], &f1, 4);
                }
                result = 0;
            }
        }
        text += g.ld32(font + 0x260);
    }
    ret(ctx, result);
}
} // namespace fn_00216c70

// ===== 0x216DC8 StaticInitDestroy_702D30 (was 00216dc8_StaticInitDestroy_702D30.cpp) =====
// 0x216DC8 StaticInitDestroy_702D30(initialize, priority): gcc's __static_initialization_and_destruction_0 for the
// static list at 0x702D30 {+0 count, +4 head, +8 tail, +0xC vtable 0x6A6570}: only for priority 0xFFFF; it either
// sets the list up empty or destroys it (unlinks and frees, with 0x2022E0, every 12-byte link {+0 item, +4 next,
// +8 prev}, the link's fields re-read for the second half, as in DestroyList_702CE0). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_00216dc8 {
PS2X_DECOMP(0x216DC8, StaticInitDestroy_702D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x702D30u, kVtable = 0x6A6570u;
    if (arg(ctx, 1) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (arg(ctx, 0) != 0)
    {
        g.st32(kList + 0xCu, kVtable);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0x4u, 0);
        ret(ctx, 0x700000u);
        return;
    }
    g.st32(kList + 0xCu, kVtable);
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(kList + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList + 0x0u, g.ld32(kList + 0x0u) - 1u);
    }
    ret(ctx, 0);
}
} // namespace fn_00216dc8

// ===== 0x216EA0 GetCurrent702D34 (was 00216ea0_GetCurrent702D34.cpp) =====
// 0x216EA0 GetCurrent702D34(): the pointer at 0x702D34 is followed once: its first word, or 0 when it is 0.
#include "ps2x_decomp.h"
namespace fn_00216ea0 {
PS2X_DECOMP(0x216EA0, GetCurrent702D34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x702D34u);
    ret(ctx, p ? g.ld32(p) : 0u);
}
} // namespace fn_00216ea0

// ===== 0x216EC0 ForEachInList_702D34 (was 00216ec0_ForEachInList_702D34.cpp) =====
// 0x216EC0 ForEachInList_702D34(): for each node of the list at 0x702D34 (node {+0 item, +4 next}): 0x217170(item).
#include "ps2x_decomp.h"
namespace fn_00216ec0 {
PS2X_DECOMP(0x216EC0, ForEachInList_702D34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0x700000u);
    for (uint32_t node = ld32(rdram, 0x702D34u); node != 0; node = ld32(rdram, node + 4u))
        call(rdram, ctx, runtime, 0x217170u, {ld32(rdram, node)});
    retVoid(ctx);
}
} // namespace fn_00216ec0

// ===== 0x216F08 Const1_75 (was 00216f08_Const1_75.cpp) =====
// 0x216F08 Const1_75(): returns the float 1.75 (0x3FE00000).
#include "ps2x_decomp.h"
namespace fn_00216f08 {
PS2X_DECOMP(0x216F08, Const1_75, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    fret(ctx, asFloat(0x3FE00000u));
}
} // namespace fn_00216f08

// ===== 0x216F18 SetGlobal5C02AC_216F18 (was 00216f18_SetGlobal5C02AC_216F18.cpp) =====
// 0x216F18 SetGlobal5C02AC_216F18(value): the word at 0x5C02AC = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_00216f18 {
PS2X_DECOMP(0x216F18, SetGlobal5C02AC_216F18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x5C02ACu, value);
    ret(ctx, 0x5C0000u);
}
} // namespace fn_00216f18

// ===== 0x216F28 CreateFirstIfEmpty_702D34 (was 00216f28_CreateFirstIfEmpty_702D34.cpp) =====
// 0x216F28 CreateFirstIfEmpty_702D34(p): 0 when the list at 0x702D34 has a first node whose item is set; otherwise
// obj = 0x2023C0(0x29C, 2) (allocate) and 0x214A90(obj, p) (tail).
#include "ps2x_decomp.h"
namespace fn_00216f28 {
PS2X_DECOMP(0x216F28, CreateFirstIfEmpty_702D34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    const uint32_t head = ld32(rdram, 0x702D34u);
    const uint32_t first = head != 0 ? ld32(rdram, head) : 0u;
    setReg(ctx, 3, first);
    if (first != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x29Cu, 2u});
    call(rdram, ctx, runtime, 0x214A90u, {obj, p});
    retVoid(ctx);
}
} // namespace fn_00216f28

// ===== 0x216F90 Call217860Fields4C (was 00216f90_Call217860Fields4C.cpp) =====
// 0x216F90 Call217860Fields4C(obj, a, b): 0x217860(a, b, obj + 0x4C, obj + 0x50).
#include "ps2x_decomp.h"
namespace fn_00216f90 {
PS2X_DECOMP(0x216F90, Call217860Fields4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg(ctx, 6, obj + 0x4Cu);
    setReg(ctx, 7, obj + 0x50u);
    call(rdram, ctx, runtime, 0x217860u);
    retVoid(ctx);
}
} // namespace fn_00216f90

// ===== 0x216FC0 Call217908Fields44 (was 00216fc0_Call217908Fields44.cpp) =====
// 0x216FC0 Call217908Fields44(obj, a, b): 0x217908(a, b, obj + 0x44, obj + 0x48).
#include "ps2x_decomp.h"
namespace fn_00216fc0 {
PS2X_DECOMP(0x216FC0, Call217908Fields44, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg(ctx, 6, obj + 0x44u);
    setReg(ctx, 7, obj + 0x48u);
    call(rdram, ctx, runtime, 0x217908u);
    retVoid(ctx);
}
} // namespace fn_00216fc0

// ===== 0x216FF0 LoadAndRelocateTable (was 00216ff0_LoadAndRelocateTable.cpp) =====
// 0x216FF0 LoadAndRelocateTable(obj, a, b): result = 0x2179B0(a, b, &obj->header (+0x54), &obj->entries (+0x58));
// then each 16-byte entry's +8 offset gets the address just past the entries (entries + count * 16, count = u16
// at header+8) added, and 0x216678(obj) runs. Returns the load result.
#include "ps2x_decomp.h"
namespace fn_00216ff0 {
PS2X_DECOMP(0x216FF0, LoadAndRelocateTable, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x2179B0u, {arg(ctx, 1), arg(ctx, 2), obj + 0x54u, obj + 0x58u});
    const uint32_t count = g.ld16(g.ld32(obj + 0x54u) + 0x8u);
    const uint32_t data = g.ld32(obj + 0x58u) + (count << 4);
    uint32_t i = 0;
    if (count != 0)
        do
        {
            const uint32_t entry = g.ld32(obj + 0x58u) + (i << 4);
            g.st32(entry + 0x8u, data + g.ld32(entry + 0x8u));
            ++i;
        } while (i < g.ld16(g.ld32(obj + 0x54u) + 0x8u)); // count re-read, as the game does
    call(rdram, ctx, runtime, 0x216678u, {obj, data, i}); // (a1, a2 still hold data and the index)
    ret(ctx, result);
}
} // namespace fn_00216ff0

// ===== 0x217090 Dtor_6A6518 (was 00217090_Dtor_6A6518.cpp) =====
// 0x217090 Dtor_6A6518(obj, flags): destructor of a class with vtable 0x6A6518 at +0x298: the link {item, next, prev}
// holding obj is taken out of the static list at 0x702D30 {count, head, tail} and freed (0x2022E0), the count going
// down; with flags & 1 the object is freed too.
#include "ps2x_decomp.h"
namespace fn_00217090 {
PS2X_DECOMP(0x217090, Dtor_6A6518, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    constexpr uint32_t kList = 0x702D30u;
    g.st32(obj + 0x298u, 0x6A6518u);
    uint32_t link = g.ld32(kList + 0x4u);
    while (link != 0 && g.ld32(link) != obj)
        link = g.ld32(link + 0x4u);
    if (link != 0)
    {
        const uint32_t next = g.ld32(link + 0x4u), prev = g.ld32(link + 0x8u);
        if (prev == 0)
            g.st32(kList + 0x4u, next);
        else
            g.st32(prev + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u); // read again after the store
        if (next2 == 0)
            g.st32(kList + 0x8u, prev2);
        else
            g.st32(next2 + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList, g.ld32(kList) - 1u);
    }
    setReg(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00217090

// ===== 0x217170 Call217748 (was 00217170_Call217748.cpp) =====
// 0x217170 Call217748(...): passes its arguments on to 0x217748.
#include "ps2x_decomp.h"
namespace fn_00217170 {
PS2X_DECOMP(0x217170, Call217748, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x217748u);
    retVoid(ctx);
}
} // namespace fn_00217170

// ===== 0x217190 DrawTextAt_217190 (was 00217190_DrawTextAt_217190.cpp) =====
// 0x217190 DrawTextAt(font, x, y, text, scale f12): when the font is ready (0x2176A8(font, x)) it is reset
// (ResetFont25C), +0x278 = +0x1C, and unless the text's first 4 bytes equal those of the last text (+0x27C) the
// text is kept at +0x27C and +0x284. Then 0x215088(font, x, y, text, f12 = 0x215DD8(font, x, scale, 0), f13 = scale)
// draws it. Returns what that returns, or 0 when the font is not ready.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00217190 {
PS2X_DECOMP(0x217190, DrawTextAt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), x = arg(ctx, 1), y = arg(ctx, 2), text = arg(ctx, 3);
    const float scale = farg(ctx, 0);
    const Frame frame(ctx, 0x60);

    if (call(rdram, ctx, runtime, 0x2176A8u, {font, x}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x217598u, {font}); // ResetFont25C
    g.st32(font + 0x278u, g.ld32(font + 0x1Cu));
    const uint32_t last = g.ld32(font + 0x27Cu);
    bool same = false;
    if (text != 0 && last != 0 && g.ld8(text) == g.ld8(last) && g.ld8(text + 1u) == g.ld8(last + 1u) &&
        g.ld8(text + 2u) == g.ld8(last + 2u))
        same = g.ld8(text + 3u) == g.ld8(last + 3u);
    if (!same)
    {
        g.st32(font + 0x27Cu, text);
        g.st32(font + 0x284u, text);
    }
    ctx->f[12] = scale;
    ctx->f[13] = 0.0f;
    call(rdram, ctx, runtime, 0x215DD8u, {font, x});
    ctx->f[12] = ctx->f[0]; // the width it answers
    ctx->f[13] = scale;
    (static_cast<void>(call(rdram, ctx, runtime, 0x215088u, {font, x, y, text})), retVoid(ctx));
}
} // namespace fn_00217190

// ===== 0x2172B0 DrawTextAt_2172B0 (was 002172b0_DrawTextAt_2172B0.cpp) =====
// 0x2172B0 DrawTextAt_2172B0(font, x, y, text, scale f12): DrawTextAt with the other font state: when the font is
// ready (Set25C_216C70b = 0x2176F0(font, x)) it is set up (InitState25C), +0x278 = +0x1C, and unless the text's
// first 4 bytes equal those of the last text (+0x27C) the text is kept at +0x27C and +0x284. Then 0x215088(font, x, y, text, f12 = 0x215DD8(font, x, scale, 0), f13 = scale)
// draws it. Returns what that returns, or 0 when the font is not ready.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_002172b0 {
PS2X_DECOMP(0x2172B0, DrawTextAt_2172B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0), x = arg(ctx, 1), y = arg(ctx, 2), text = arg(ctx, 3);
    const float scale = farg(ctx, 0);
    const Frame frame(ctx, 0x60);

    if (call(rdram, ctx, runtime, 0x2176F0u, {font, x}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2175B8u, {font}); // InitState25C
    g.st32(font + 0x278u, g.ld32(font + 0x1Cu));
    const uint32_t last = g.ld32(font + 0x27Cu);
    bool same = false;
    if (text != 0 && last != 0 && g.ld8(text) == g.ld8(last) && g.ld8(text + 1u) == g.ld8(last + 1u) &&
        g.ld8(text + 2u) == g.ld8(last + 2u))
        same = g.ld8(text + 3u) == g.ld8(last + 3u);
    if (!same)
    {
        g.st32(font + 0x27Cu, text);
        g.st32(font + 0x284u, text);
    }
    ctx->f[12] = scale;
    ctx->f[13] = 0.0f;
    call(rdram, ctx, runtime, 0x215DD8u, {font, x});
    ctx->f[12] = ctx->f[0]; // the width it answers
    ctx->f[13] = scale;
    (static_cast<void>(call(rdram, ctx, runtime, 0x215088u, {font, x, y, text})), retVoid(ctx));
}
} // namespace fn_002172b0

// ===== 0x2173B0 ApplyWithTag (was 002173b0_ApplyWithTag.cpp) =====
// 0x2173B0 ApplyWithTag(obj, a, b, tag, c, f12 = value): when 0x2176F0 (same arguments) agrees, runs 0x2175B8(obj),
// copies +0x1C to +0x278 and, unless the 4-byte tag equals the current one (+0x27C, both set), makes tag the
// current one (+0x27C and +0x284); then 0x2157B8(obj, a, b, tag, c, value) gives the result. 0 otherwise.
#include "ps2x_decomp.h"
namespace fn_002173b0 {
PS2X_DECOMP(0x2173B0, ApplyWithTag, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), tag = arg(ctx, 3), c = arg(ctx, 4);
    const float value = ctx->f[12]; // kept in f20 across the calls, as the game does
    if (call(rdram, ctx, runtime, 0x2176F0u, {}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2175B8u, {obj});
    g.st32(obj + 0x278u, g.ld32(obj + 0x1Cu));
    const uint32_t current = g.ld32(obj + 0x27Cu);
    bool same = false;
    if (tag != 0 && current != 0)
        same = g.ld8(tag + 0u) == g.ld8(current + 0u) && g.ld8(tag + 1u) == g.ld8(current + 1u) &&
               g.ld8(tag + 2u) == g.ld8(current + 2u) && g.ld8(tag + 3u) == g.ld8(current + 3u);
    if (!same)
    {
        g.st32(obj + 0x27Cu, tag);
        g.st32(obj + 0x284u, tag);
    }
    ctx->f[12] = value;
    call(rdram, ctx, runtime, 0x2157B8u, {obj, a, b, tag, c});
    retVoid(ctx);
}
} // namespace fn_002173b0

// ===== 0x2174A8 Call2175B8Then215DD8 (was 002174a8_Call2175B8Then215DD8.cpp) =====
// 0x2174A8 Call2175B8Then215DD8(a, b, x f12, y f13): 0x2175B8(a, b, x, y), then returns 0x215DD8(a, b, x, y).
#include "ps2x_decomp.h"
namespace fn_002174a8 {
PS2X_DECOMP(0x2174A8, Call2175B8Then215DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    const float x = ctx->f[12], y = ctx->f[13];
    call(rdram, ctx, runtime, 0x2175B8u);
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    ctx->f[12] = x;
    ctx->f[13] = y;
    call(rdram, ctx, runtime, 0x215DD8u);
    retVoid(ctx);
}
} // namespace fn_002174a8

// ===== 0x217510 Start2157B8At (was 00217510_Start2157B8At.cpp) =====
// 0x217510 Start2157B8At(obj, a, pos, f): pos's 16 bytes are copied to the stack (any alignment) with the 4th word
// set to 0; InitState25C(obj) (0x2175B8); 0x2157B8(obj, a, &copy, 0, 0) with f in f12. Returns word obj+0x270.
#include "ps2x_decomp.h"
namespace fn_00217510 {
PS2X_DECOMP(0x217510, Start2157B8At, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), pos = arg(ctx, 2);
    const float f = farg(ctx, 0);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    stf(rdram, frame.at(0x40), ctx->f[20]);
    const uint32_t copy = frame.at(0);
    const uint64_t low = g.ldu64(pos), high = g.ldu64(pos + 8u);
    g.st64(copy, low);
    g.st64(copy + 8u, high);
    g.st32(copy + 0xCu, 0);
    call(rdram, ctx, runtime, 0x2175B8u, {obj});
    ctx->f[12] = f;
    call(rdram, ctx, runtime, 0x2157B8u, {obj, a, copy, 0u, 0u});
    ret(ctx, g.ld32(obj + 0x270u));
}
} // namespace fn_00217510

// ===== 0x217598 ResetFont25C (was 00217598_ResetFont25C.cpp) =====
// 0x217598 ResetFont25C(obj): zeroes obj+0x26C, +0x25C (byte), +0x264, +0x268 and sets +0x260 = 1; returns 1 (see
// CacheGlyphs).
#include "ps2x_decomp.h"
namespace fn_00217598 {
PS2X_DECOMP(0x217598, ResetFont25C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x26C, 0);
    g.st32(obj + 0x260, 1);
    g.st8(obj + 0x25C, 0);
    g.st32(obj + 0x264, 0);
    g.st32(obj + 0x268, 0);
    ret(ctx, 1);
}
} // namespace fn_00217598

// ===== 0x2175B8 InitState25C (was 002175b8_InitState25C.cpp) =====
// 0x2175B8 InitState25C(obj): obj {+0x260 2, +0x25C byte 0xFF, +0x264 1, +0x268 8, +0x26C 0}; returns 2.
#include "ps2x_decomp.h"
namespace fn_002175b8 {
PS2X_DECOMP(0x2175B8, InitState25C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x260u, 2);
    g.st8(obj + 0x25Cu, 0xFF);
    g.st32(obj + 0x264u, 1);
    g.st32(obj + 0x268u, 8);
    g.st32(obj + 0x26Cu, 0);
    ret(ctx, 2);
}
} // namespace fn_002175b8

// ===== 0x2175F8 Set25C_216108 (was 002175f8_Set25C_216108.cpp) =====
// 0x2175F8 Set25C_216108(obj): u8 obj+0x25C = 0xFF, +0x260 = 2, +0x264 = 1, +0x268 = 8, +0x26C = 0, then returns
// 0x216108(obj) (t0 = 1 and t1 = 8 are left in the 5th/6th argument registers, as the game does).
#include "ps2x_decomp.h"
namespace fn_002175f8 {
PS2X_DECOMP(0x2175F8, Set25C_216108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st8(obj + 0x25Cu, 0xFF);
    g.st32(obj + 0x260u, 2);
    g.st32(obj + 0x264u, 1);
    g.st32(obj + 0x268u, 8);
    g.st32(obj + 0x26Cu, 0);
    setReg(ctx, 3, 2);
    setReg(ctx, 8, 1);
    setReg(ctx, 9, 8);
    call(rdram, ctx, runtime, 0x216108u);
    retVoid(ctx);
}
} // namespace fn_002175f8

// ===== 0x217650 SetSlotRecord_702D34 (was 00217650_SetSlotRecord_702D34.cpp) =====
// 0x217650 SetSlotRecord_702D34(i, j): for the set s = *(word at 0x702D34) (none when either is 0): slot i of the
// table at s+0x3C = (records at s+0x38) + j * 0x18. Returns the slot's address, or 0.
#include "ps2x_decomp.h"
namespace fn_00217650 {
PS2X_DECOMP(0x217650, SetSlotRecord_702D34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t holder = g.ld32(0x702D34u);
    const uint32_t set = holder != 0 ? g.ld32(holder) : 0u;
    if (set == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t records = g.ld32(set + 0x38u);
    const uint32_t slot = (arg(ctx, 0) << 2) + g.ld32(set + 0x3Cu);
    g.st32(slot, records + arg(ctx, 1) * 0x18u);
    ret(ctx, slot);
}
} // namespace fn_00217650

// ===== 0x2176A8 Reset25C_216C70 (was 002176a8_Reset25C_216C70.cpp) =====
// 0x2176A8 Reset25C_216C70(obj): returns 1 if obj+0x54 is 0; else obj+0x260 = 1, u8 +0x25C, +0x264, +0x268, +0x26C =
// 0 and returns 0x216C70(obj).
#include "ps2x_decomp.h"
namespace fn_002176a8 {
PS2X_DECOMP(0x2176A8, Reset25C_216C70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x54u) == 0)
        return ret(ctx, 1);
    g.st32(obj + 0x260u, 1);
    g.st8(obj + 0x25Cu, 0);
    g.st32(obj + 0x264u, 0);
    g.st32(obj + 0x268u, 0);
    g.st32(obj + 0x26Cu, 0);
    call(rdram, ctx, runtime, 0x216C70u);
    retVoid(ctx);
}
} // namespace fn_002176a8

// ===== 0x2176F0 Set25C_216C70b (was 002176f0_Set25C_216C70b.cpp) =====
// 0x2176F0 Set25C_216C70b(obj): returns 1 if obj+0x54 is 0; else +0x264 = 1, +0x260 = 2, u8 +0x25C = 0xFF, +0x268 = 8,
// +0x26C = 0 and returns 0x216C70(obj) (a2 = 8 and a3 = obj are left in the argument registers, as the game does).
#include "ps2x_decomp.h"
namespace fn_002176f0 {
PS2X_DECOMP(0x2176F0, Set25C_216C70b, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x54u) == 0)
        return ret(ctx, 1);
    g.st32(obj + 0x264u, 1);
    g.st32(obj + 0x260u, 2);
    g.st8(obj + 0x25Cu, 0xFF);
    g.st32(obj + 0x268u, 8);
    g.st32(obj + 0x26Cu, 0);
    setReg(ctx, 3, 0xFF);
    setReg(ctx, 6, 8);
    setReg64(ctx, 7, obj64);
    call(rdram, ctx, runtime, 0x216C70u);
    retVoid(ctx);
}
} // namespace fn_002176f0

// ===== 0x217748 FlushPending28C (was 00217748_FlushPending28C.cpp) =====
// 0x217748 FlushPending28C(obj): nothing when the list at obj+0x28C is empty. Otherwise obj+0x294 =
// 0x2287C8(word obj+0x290, 0, 3); each node of the list (next at node+0x10) goes to 0x216A80(obj, node) and the
// list head steps on; then 0x2282C0(word obj+0x290).
#include "ps2x_decomp.h"
namespace fn_00217748 {
PS2X_DECOMP(0x217748, FlushPending28C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, 0);
    if (ld32(rdram, obj + 0x28Cu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    st32(rdram, obj + 0x294u, call(rdram, ctx, runtime, 0x2287C8u, {ld32(rdram, obj + 0x290u), 0u, 3u}));
    while (ld32(rdram, obj + 0x28Cu) != 0)
    {
        const uint32_t node = ld32(rdram, obj + 0x28Cu);
        const uint32_t next = ld32(rdram, node + 0x10u);
        call(rdram, ctx, runtime, 0x216A80u, {obj, node});
        st32(rdram, obj + 0x28Cu, next);
        if (next == 0)
            break;
    }
    call(rdram, ctx, runtime, 0x2282C0u, {ld32(rdram, obj + 0x290u)});
    retVoid(ctx);
}
} // namespace fn_00217748

// ===== 0x2177B8 ReadSizedBlock_2177B8 (was 002177b8_ReadSizedBlock_2177B8.cpp) =====
// 0x2177B8 ReadSizedBlock_2177B8(source, stream, &header, &data): header = 0x2023C0(0xC, 2) (allocate) gets source's first
// 8 bytes (copied unaligned; size at +4) and 4 more bytes read from the stream into +8 with 0x205F68(stream,
// header + 8, 4, 1); then a block of the size at header+4 from 0x202490(size, 2) is read in full with 0x205F68.
// The header and the block go to the two out-pointers. Returns 1. (Same code as the other two ReadSizedBlock copies.)
#include "ps2x_decomp.h"
namespace fn_002177b8 {
PS2X_DECOMP(0x2177B8, ReadSizedBlock_2177B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), stream = arg(ctx, 1), headerOut = arg(ctx, 2), dataOut = arg(ctx, 3);
    const uint32_t header = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(headerOut, header);
    g.stu64(header, g.ldu64(source));
    call(rdram, ctx, runtime, 0x205F68u, {stream, header + 0x8u, 4u, 1u});
    const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {g.ld32(g.ld32(headerOut) + 0x4u), 2u});
    g.st32(dataOut, data);
    call(rdram, ctx, runtime, 0x205F68u, {stream, data, g.ld32(g.ld32(headerOut) + 0x4u), 1u});
    ret(ctx, 1);
}
} // namespace fn_002177b8

// ===== 0x217860 ReadSizedBlock_217860 (was 00217860_ReadSizedBlock_217860.cpp) =====
// 0x217860 ReadSizedBlock_217860(source, stream, &header, &data): header = 0x2023C0(0xC, 2) (allocate) gets source's first
// 8 bytes (copied unaligned; size at +4) and 4 more bytes read from the stream into +8 with 0x205F68(stream,
// header + 8, 4, 1); then a block of the size at header+4 from 0x202490(size, 2) is read in full with 0x205F68.
// The header and the block go to the two out-pointers. Returns 1. (Same code as the other two ReadSizedBlock copies.)
#include "ps2x_decomp.h"
namespace fn_00217860 {
PS2X_DECOMP(0x217860, ReadSizedBlock_217860, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), stream = arg(ctx, 1), headerOut = arg(ctx, 2), dataOut = arg(ctx, 3);
    const uint32_t header = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(headerOut, header);
    g.stu64(header, g.ldu64(source));
    call(rdram, ctx, runtime, 0x205F68u, {stream, header + 0x8u, 4u, 1u});
    const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {g.ld32(g.ld32(headerOut) + 0x4u), 2u});
    g.st32(dataOut, data);
    call(rdram, ctx, runtime, 0x205F68u, {stream, data, g.ld32(g.ld32(headerOut) + 0x4u), 1u});
    ret(ctx, 1);
}
} // namespace fn_00217860

// ===== 0x217908 ReadSizedBlock_217908 (was 00217908_ReadSizedBlock_217908.cpp) =====
// 0x217908 ReadSizedBlock_217908(source, stream, &header, &data): header = 0x2023C0(0xC, 2) (allocate) gets source's first
// 8 bytes (copied unaligned; size at +4) and 4 more bytes read from the stream into +8 with 0x205F68(stream,
// header + 8, 4, 1); then a block of the size at header+4 from 0x202490(size, 2) is read in full with 0x205F68.
// The header and the block go to the two out-pointers. Returns 1. (Same code as the other two ReadSizedBlock copies.)
#include "ps2x_decomp.h"
namespace fn_00217908 {
PS2X_DECOMP(0x217908, ReadSizedBlock_217908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), stream = arg(ctx, 1), headerOut = arg(ctx, 2), dataOut = arg(ctx, 3);
    const uint32_t header = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(headerOut, header);
    g.stu64(header, g.ldu64(source));
    call(rdram, ctx, runtime, 0x205F68u, {stream, header + 0x8u, 4u, 1u});
    const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {g.ld32(g.ld32(headerOut) + 0x4u), 2u});
    g.st32(dataOut, data);
    call(rdram, ctx, runtime, 0x205F68u, {stream, data, g.ld32(g.ld32(headerOut) + 0x4u), 1u});
    ret(ctx, 1);
}
} // namespace fn_00217908

// ===== 0x2179B0 ReadSizedBlock16 (was 002179b0_ReadSizedBlock16.cpp) =====
// 0x2179B0 ReadSizedBlock16(source, stream, &header, &data): header = 0x2023C0(0x10, 2) (allocate) gets source's first
// 8 bytes (copied unaligned; size at +4) and 8 more bytes read from the stream into +8 with 0x205F68(stream,
// header + 8, 8, 1); then a block of the size at header+4 from 0x202490(size, 2) is read in full with 0x205F68.
// The header and the block go to the two out-pointers. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002179b0 {
PS2X_DECOMP(0x2179B0, ReadSizedBlock16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), stream = arg(ctx, 1), headerOut = arg(ctx, 2), dataOut = arg(ctx, 3);
    const uint32_t header = call(rdram, ctx, runtime, 0x2023C0u, {0x10u, 2u});
    g.st32(headerOut, header);
    g.stu64(header, g.ldu64(source));
    call(rdram, ctx, runtime, 0x205F68u, {stream, header + 0x8u, 8u, 1u});
    const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {g.ld32(g.ld32(headerOut) + 0x4u), 2u});
    g.st32(dataOut, data);
    call(rdram, ctx, runtime, 0x205F68u, {stream, data, g.ld32(g.ld32(headerOut) + 0x4u), 1u});
    ret(ctx, 1);
}
} // namespace fn_002179b0

// ===== 0x217A58 Dtor_6A6570 (was 00217a58_Dtor_6A6570.cpp) =====
// 0x217A58 Dtor_6A6570(list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable
// to 0x6A6570, unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the head (the
// link's fields re-read for the second half of the unlink, as the game does), then frees the list itself when
// flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"
namespace fn_00217a58 {
PS2X_DECOMP(0x217A58, Dtor_6A6570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(list + 0xCu, 0x6A6570u);
    for (uint32_t link = g.ld32(list + 0x4u); link != 0; link = g.ld32(list + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : list + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : list + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(list + 0x0u, g.ld32(list + 0x0u) - 1u);
    }
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
} // namespace fn_00217a58

// ===== 0x217B08 StaticInit_216DC8 (was 00217b08_StaticInit_216DC8.cpp) =====
// 0x217B08 StaticInit_216DC8(): runs the file's static constructors: 0x216DC8(1, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"
namespace fn_00217b08 {
PS2X_DECOMP(0x217B08, StaticInit_216DC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x216DC8u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00217b08

// ===== 0x217B28 StaticDestroy_216DC8 (was 00217b28_StaticDestroy_216DC8.cpp) =====
// 0x217B28 StaticDestroy_216DC8(): runs the file's static destructors: 0x216DC8(0, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"
namespace fn_00217b28 {
PS2X_DECOMP(0x217B28, StaticDestroy_216DC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x216DC8u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00217b28

// ===== 0x217B48 ReadCollision_217B48 (was 00217b48_ReadCollision_217B48.cpp) =====
// 0x217B48 ReadCollision(stream): reads a collision chunk: the magic 0x0C011B59 and version 1 (anything else, or no
// stream, is 0), then a 0x34-byte record of six counts (+0x18..+0x2C) and their arrays: 16-byte entries (+0x18
// -> +0), 8-byte (+0x1C -> +4), shorts (+0x20 -> +8, none without a count), 16-byte (+0x24 -> +0xC), 8-byte
// (+0x28 -> +0x10) and shorts (+0x2C -> +0x14), all allocated first (but +8) and read straight
// (RwStreamRead 0x24D518). Returns the record.
#include "ps2x_decomp.h"
namespace fn_00217b48 {
PS2X_DECOMP(0x217B48, ReadCollision, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    if (stream == 0)
        return ret(ctx, 0u);
    const auto readInt = [&](uint32_t to) { call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4u}); }; // RwStreamReadInt32
    const auto alloc = [&](uint32_t size) { return call(rdram, ctx, runtime, 0x202490u, {size, 2u}); };
    const auto read = [&](uint32_t to, uint32_t size) { call(rdram, ctx, runtime, 0x24D518u, {stream, to, size}); };
    g.st32(frame.at(0), 0u);
    readInt(frame.at(0));
    if (g.ld32(frame.at(0)) != 0x0C011B59u)
        return ret(ctx, 0u);
    g.st32(frame.at(4), 0xFFFFFFFFu);
    readInt(frame.at(4));
    if (g.ld32(frame.at(4)) != 1u)
        return ret(ctx, 0u);

    const uint32_t c = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
    for (uint32_t k = 0; k < 0x30u; k += 4u)
        g.st32(c + k, 0u);
    for (uint32_t off = 0x18u; off <= 0x2Cu; off += 4u) // the six counts
        readInt(c + off);
    g.st32(c + 4u, alloc(g.ld32(c + 0x1Cu) << 3));
    g.st32(c + 0u, alloc(g.ld32(c + 0x18u) << 4));
    g.st32(c + 0xCu, alloc(g.ld32(c + 0x24u) << 4));
    g.st32(c + 0x10u, alloc(g.ld32(c + 0x28u) << 3));
    const uint32_t shorts = alloc(g.ld32(c + 0x2Cu) << 1);
    const uint32_t n0 = g.ld32(c + 0x18u), a0 = g.ld32(c);
    g.st32(c + 0x14u, shorts);
    read(a0, n0 << 4);
    read(g.ld32(c + 4u), g.ld32(c + 0x1Cu) << 3);
    if (g.ld32(c + 0x20u) != 0)
    {
        const uint32_t p = alloc(g.ld32(c + 0x20u) << 1);
        g.st32(c + 8u, p);
        read(p, g.ld32(c + 0x20u) << 1);
    }
    else
        g.st32(c + 8u, 0u);
    read(g.ld32(c + 0xCu), g.ld32(c + 0x24u) << 4);
    read(g.ld32(c + 0x10u), g.ld32(c + 0x28u) << 3);
    read(g.ld32(c + 0x14u), g.ld32(c + 0x2Cu) << 1);
    ret(ctx, c);
}
} // namespace fn_00217b48

// ===== 0x217D70 SegmentHitPolygons_217D70 (was 00217d70_SegmentHitPolygons_217D70.cpp) =====
// 0x217D70 SegmentHitPolygons(sector, count, first, line): finds where the segment line {+0 start, +0xC end}
// first meets one of count polygons of a collision sector (sector: +0 vertices (16 bytes), +4 polygons (8 bytes:
// three u16 vertex indices, +6 plane index in the low 13 bits), +8 two-byte extra info, +0xC planes (normal,
// distance), +0x14 u16 polygon index list, +0x18 count of vertex-based infos, +0x30 result block). With one polygon
// first is its index, otherwise first indexes the list. With a count of 0 it is handed to 0x2182D8 (unless first
// is 0, which returns 0).
// A polygon is tried when the ends are on opposite sides of its plane or either end is within 0.1 of it; the
// crossing fraction t = -d1 / (d2 - d1) must beat the best so far (starting at 1.1), the crossing point must be
// inside all three edges and d2 - d1 must not be 0. The nearest hit goes to the result block: point, polygon index,
// plane, and two info bytes (from the vertex table +0xC for indices under +0x18, else the +8 table). Returns 1 on
// a hit (also when there is no result block), 0 otherwise; f0 is left as the game leaves it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00217d70 {
PS2X_DECOMP(0x217D70, SegmentHitPolygons, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t sector64 = reg64(ctx, 4), first64 = reg64(ctx, 6), line64 = reg64(ctx, 7);
    const uint32_t sector = static_cast<uint32_t>(sector64), line = static_cast<uint32_t>(line64);
    const uint32_t first = static_cast<uint32_t>(first64);
    int32_t count = static_cast<int32_t>(arg(ctx, 1));

    if (reg64(ctx, 5) == 0)
    {
        if (first64 == 0)
            return ret(ctx, 0u);
        const Frame frame(ctx, 0x60);
        st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
        setReg64(ctx, 8, reg64(ctx, 5));
        setReg64(ctx, 10, sector64);
        setReg64(ctx, 5, first64);
        setReg64(ctx, 6, line64);
        call(rdram, ctx, runtime, 0x2182D8u, {}); // SplitSegmentBsp
        return retVoid(ctx);
    }

    const uint32_t vertices = g.ld32(sector), planes = g.ld32(sector + 0xCu);
    uint32_t list = 0, index, poly;
    if (count == 1)
        index = first;
    else
    {
        list = g.ld32(sector + 0x14u) + first * 2u;
        index = g.ld16(list);
        list += 2u;
    }
    poly = g.ld32(sector + 4u) + index * 8u;

    // PS2RECOMP-QUIRK: float math and compares (mul.s / add.s / sub.s / div.s / neg.s / c.lt.s / c.le.s) round to
    // nearest IEEE here; the EE FPU chops and has no NaN / Inf / denormals; div.s by 0 sets the DZ flag
    float best = fbits(0x3F8CCCCDu); // 1.1
    uint32_t bestPoly = 0, bestIndex = static_cast<uint32_t>(-1);
    float bestPoint[3] = {0, 0, 0};
    float f0 = ctx->f[0];
    const float zero = 0.0f, near = fbits(0x3C23D70Au); // 0.01
    const auto plane = [&](uint32_t p) { return planes + (g.ld16(p + 6u) & 0x1FFFu) * 16u; };
    while (count > 0)
    {
        const uint32_t pl = plane(poly);
        const float nx = g.ldf(pl), ny = g.ldf(pl + 4u), nz = g.ldf(pl + 8u), d = g.ldf(pl + 0xCu);
        const float sx = g.ldf(line), sy = g.ldf(line + 4u), sz = g.ldf(line + 8u);
        const float ex = g.ldf(line + 0xCu), ey = g.ldf(line + 0x10u), ez = g.ldf(line + 0x14u);
        const float d1 = add_s(add_s(add_s(mul_s(nx, sx), mul_s(ny, sy)), mul_s(nz, sz)), d);
        f0 = add_s(add_s(mul_s(nx, ex), mul_s(ny, ey)), mul_s(nz, ez));
        const float d2 = add_s(f0, d);
        const float span = sub_s(d2, d1);
        bool tryIt;
        if (le_s(zero, d1) && lt_s(d2, zero))
            tryIt = true;
        else if (lt_s(d1, zero) && lt_s(zero, d2))
            tryIt = true;
        else
        {
            f0 = mul_s(d1, d1);
            tryIt = lt_s(f0, near);
            if (!tryIt)
            {
                f0 = mul_s(d2, d2);
                tryIt = lt_s(f0, near);
            }
        }
        if (tryIt)
        {
            f0 = neg_s(d1);
            const float t = div_s(f0, span);
            if (lt_s(t, best))
            {
                const float px = add_s(mul_s(sub_s(ex, sx), t), sx);
                f0 = mul_s(sub_s(ey, sy), t);
                const float py = add_s(f0, sy);
                const float pz = add_s(mul_s(sub_s(ez, sz), t), sz);
                const uint32_t v[3] = {vertices + g.ld16(poly) * 16u, vertices + g.ld16(poly + 2u) * 16u,
                                       vertices + g.ld16(poly + 4u) * 16u};
                bool inside = true;
                for (int e = 0; e < 3 && inside; ++e) // edges v0->v1, v1->v2, v2->v0
                {
                    const uint32_t a = v[e], b = v[(e + 1) % 3];
                    const float exx = sub_s(g.ldf(b), g.ldf(a)), eyy = sub_s(g.ldf(b + 4u), g.ldf(a + 4u));
                    const float ezz = sub_s(g.ldf(b + 8u), g.ldf(a + 8u));
                    const float qx = sub_s(px, g.ldf(a)), qy = sub_s(py, g.ldf(a + 4u)), qz = sub_s(pz, g.ldf(a + 8u));
                    const float cx = sub_s(mul_s(eyy, nz), mul_s(ezz, ny));
                    const float cy = sub_s(mul_s(ezz, nx), mul_s(exx, nz));
                    const float cz = sub_s(mul_s(exx, ny), mul_s(eyy, nx));
                    f0 = e == 2 ? nx : ny;
                    inside = lt_s(zero, add_s(add_s(mul_s(qx, cx), mul_s(qy, cy)), mul_s(qz, cz)));
                }
                if (inside)
                {
                    f0 = mul_s(span, span);
                    if (lt_s(zero, f0))
                    {
                        bestPoint[0] = px;
                        bestPoint[1] = py;
                        bestPoint[2] = pz;
                        best = t;
                        bestPoly = poly;
                        bestIndex = index;
                    }
                }
            }
        }
        if (--count == 0)
            break;
        index = g.ld16(list);
        list += 2u;
        poly = g.ld32(sector + 4u) + index * 8u;
    }
    ctx->f[0] = f0;
    if (bestPoly == 0)
        return ret(ctx, 0u);
    const uint32_t result = g.ld32(sector + 0x30u);
    if (result == 0)
        return ret(ctx, 1u);
    for (uint32_t k = 0; k < 3u; ++k)
        g.stf(result + 4u * k, bestPoint[k]);
    g.st32(g.ld32(sector + 0x30u) + 0xCu, bestIndex);
    const uint32_t pl = plane(bestPoly);
    const uint32_t r = g.ld32(sector + 0x30u);
    g.stu64(r + 0x10u, g.ldu64(pl));
    g.st32(r + 0x18u, g.ld32(pl + 8u));
    ctx->f[0] = g.ldf(pl + 0xCu);
    g.stf(g.ld32(sector + 0x30u) + 0x1Cu, ctx->f[0]);
    const uint32_t infoCount = g.ld32(sector + 0x18u);
    const uint32_t info = static_cast<int32_t>(bestIndex) < static_cast<int32_t>(infoCount)
                              ? g.ld32(sector) + bestIndex * 16u + 0xCu
                              : g.ld32(sector + 8u) + (bestIndex - infoCount) * 2u;
    g.st32(g.ld32(sector + 0x30u) + 0x20u, g.ld8(info));
    g.st32(g.ld32(sector + 0x30u) + 0x24u, g.ld8(info + 1u));
    ret(ctx, 1u);
}
} // namespace fn_00217d70

// ===== 0x2182D8 SplitSegmentBsp_2182D8 (was 002182d8_SplitSegmentBsp_2182D8.cpp) =====
// 0x2182D8 SplitSegmentBsp(tree, node, segment): walks a BSP tree (nodes +0x10, 8 bytes: plane index, front leaf,
// back leaf, front child, back child; planes +0xC, 16 bytes) with a segment (from +0, to +0xC). Both ends in front
// (or both behind) take that side: a leaf, or child 0, goes to 0x217D70 (tree, leaf, child, segment), else the walk
// goes on at the child. A segment that crosses the plane (or a child naming its own node) is cut at the plane: the
// near half goes to 0x217D70 on the near side first, and when that answers 0 the far half on the far side; a near
// answer that is not 0 returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002182d8 {
PS2X_DECOMP(0x2182D8, SplitSegmentBsp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tree = arg(ctx, 0), seg = arg(ctx, 2);
    uint32_t idx = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s / div.s / neg.s) and compares (c.lt.s / c.le.s) round and
    // compare by host IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    for (;;)
    {
        const uint32_t node = g.ld32(tree + 0x10u) + idx * 8u;
        const uint32_t plane = g.ld32(tree + 0xCu) + static_cast<uint32_t>(g.ld16(node)) * 16u;
        const float p0[3] = {g.ldf(seg), g.ldf(seg + 4u), g.ldf(seg + 8u)};
        const float p1[3] = {g.ldf(seg + 0xCu), g.ldf(seg + 0x10u), g.ldf(seg + 0x14u)};
        const float n[4] = {g.ldf(plane), g.ldf(plane + 4u), g.ldf(plane + 8u), g.ldf(plane + 0xCu)};
        const float d0 = add_s(add_s(add_s(mul_s(n[0], p0[0]), mul_s(n[1], p0[1])), mul_s(n[2], p0[2])), n[3]);
        const float d1 = add_s(add_s(add_s(mul_s(n[0], p1[0]), mul_s(n[1], p1[1])), mul_s(n[2], p1[2])), n[3]);
        ctx->f[12] = p1[0];

        // one side: +2 / +4 in front, +3 / +6 behind
        int side = -1;
        if (lt_s(0.0f, d0))
        {
            if (le_s(0.0f, d1))
                side = 0;
        }
        else if (le_s(d1, 0.0f))
            side = 1;
        if (side >= 0)
        {
            const uint32_t leaf = g.ld8(node + 2u + side), child = g.ld16(node + 4u + 2u * side);
            if (leaf != 0 || child == 0)
            {
                ctx->f[0] = d1;
                call(rdram, ctx, runtime, 0x217D70u, {tree, leaf, child, seg});
                return retVoid(ctx);
            }
            if (child != idx)
            {
                idx = child;
                continue;
            }
        }

        // cut at the plane: mid = from + (to - from) * (-d0 / (d1 - d0))
        const float t = div_s(neg_s(d0), sub_s(d1, d0));
        float mid[3];
        mid[2] = add_s(mul_s(sub_s(p1[2], p0[2]), t), p0[2]);
        mid[0] = add_s(mul_s(sub_s(p1[0], p0[0]), t), p0[0]);
        mid[1] = add_s(mul_s(sub_s(p1[1], p0[1]), t), p0[1]);
        const uint32_t m = frame.at(0), near = frame.at(0x10), far = frame.at(0x30);
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(m + k * 4u, mid[k]);
        g.stu64(near, g.ldu64(seg));
        g.st32(near + 8u, g.ld32(seg + 8u));
        g.stu64(near + 0xCu, g.ldu64(m));
        g.st32(near + 0x14u, g.ld32(m + 8u));
        g.stu64(far, g.ldu64(m));
        g.st32(far + 8u, g.ld32(m + 8u));
        g.stu64(far + 0xCu, g.ldu64(seg + 0xCu));
        g.st32(far + 0x14u, g.ld32(seg + 0x14u));
        ctx->f[0] = 0.0f;

        const uint32_t first = lt_s(0.0f, d0) ? 0u : 1u, second = first ^ 1u;
        call(rdram, ctx, runtime, 0x217D70u,
             {tree, g.ld8(node + 2u + first), g.ld16(node + 4u + 2u * first), near});
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 1u);
        call(rdram, ctx, runtime, 0x217D70u,
             {tree, g.ld8(node + 2u + second), g.ld16(node + 4u + 2u * second), far});
        return retVoid(ctx);
    }
}
} // namespace fn_002182d8

// ===== 0x218558 QuerySegmentBsp_218558 (was 00218558_QuerySegmentBsp_218558.cpp) =====
// 0x218558 QuerySegmentBsp(tree, from, to, tag): walks a BSP tree (nodes +0x10, 8 bytes: plane index, front leaf,
// back leaf, front child, back child; planes +0xC, 16 bytes) with the sphere around a segment (its midpoint, half
// its length by Vec3Length 0x24EAA0). A node the sphere straddles goes to 0x2182D8 (tree, node, segment); a side
// that ends in a leaf goes to 0x217D70 (tree, leaf, child, segment); reaching child 0 returns 0. The tag goes in
// +0x30. The segment (from, to, half delta, midpoint) is kept on the stack for the callees.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00218558 {
PS2X_DECOMP(0x218558, QuerySegmentBsp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tree = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), tag = arg(ctx, 3);
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    g.stf(frame.at(0x60), ctx->f[20]);

    // the segment on the stack: from +0, to +0xC, delta +0x20, midpoint +0x30 (copied 8 + 4 bytes at a time)
    const uint32_t seg = frame.at(0);
    const uint64_t from01 = g.ldu64(from);
    g.stu64(seg, from01);
    g.st32(seg + 8u, g.ld32(from + 8u));
    g.stu64(seg + 0xCu, g.ldu64(to));
    g.st32(seg + 0x14u, g.ld32(to + 8u));
    g.stu64(seg + 0x30u, g.ldu64(seg));
    g.st32(seg + 0x38u, g.ld32(seg + 8u));
    g.st32(tree + 0x30u, tag);

    // PS2RECOMP-QUIRK: float math (sub.s / mul.s / add.s / neg.s) and compares (c.lt.s) round and compare by host
    // IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const float half = fbits(0x3F000000u);
    float dl[3], mid[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        dl[k] = sub_s(g.ldf(seg + 0xCu + k * 4u), g.ldf(seg + k * 4u));
        g.stf(seg + 0x20u + k * 4u, dl[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
    {
        mid[k] = add_s(g.ldf(seg + 0x30u + k * 4u), mul_s(dl[k], half));
        g.stf(seg + 0x30u + k * 4u, mid[k]);
    }
    setReg64(ctx, 9, from01); // t1: the first 8 bytes copied
    setReg(ctx, 4, seg + 0x20u);
    call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length(delta)
    const float radius = mul_s(ctx->f[0], half);
    const uint32_t nodes = g.ld32(tree + 0x10u), planes = g.ld32(tree + 0xCu);
    setReg(ctx, 7, planes);
    setReg(ctx, 8, nodes);

    uint32_t idx = 0;
    for (;;)
    {
        const uint32_t node = nodes + idx * 8u;
        const uint32_t plane = planes + static_cast<uint32_t>(g.ld16(node)) * 16u;
        float dist = add_s(add_s(add_s(mul_s(g.ldf(plane), mid[0]), mul_s(g.ldf(plane + 4u), mid[1])),
                                 mul_s(g.ldf(plane + 8u), mid[2])),
                           g.ldf(plane + 0xCu));
        bool straddle;
        uint32_t leaf = 0, next = idx;
        if (lt_s(0.0f, dist))
        {
            straddle = !lt_s(radius, dist);
            if (!straddle)
                leaf = g.ld8(node + 2u), next = g.ld16(node + 4u);
        }
        else
        {
            dist = neg_s(dist);
            straddle = !lt_s(radius, dist);
            if (!straddle)
                leaf = g.ld8(node + 3u), next = g.ld16(node + 6u);
        }
        ctx->f[0] = dist;
        if (straddle)
        {
            call(rdram, ctx, runtime, 0x2182D8u, {tree, idx, seg});
            return retVoid(ctx);
        }
        if (next == 0)
            return ret(ctx, 0u);
        if (leaf != 0)
        {
            call(rdram, ctx, runtime, 0x217D70u, {tree, leaf, next, seg});
            return retVoid(ctx);
        }
        idx = next;
    }
}
} // namespace fn_00218558

// ===== 0x218748 Clear48_RetObj (was 00218748_Clear48_RetObj.cpp) =====
// 0x218748 Clear48_RetObj(obj): zeroes 12 words (+0 to +0x2C); returns obj.
#include "ps2x_decomp.h"
namespace fn_00218748 {
PS2X_DECOMP(0x218748, Clear48_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00218748

// ===== 0x218780 Dtor_218780 (was 00218780_Dtor_218780.cpp) =====
// 0x218780 Dtor_218780(obj, flags): frees the six buffers at obj+0 .. obj+0x14 (operator delete, 0x2022E0), then obj
// itself when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_00218780 {
PS2X_DECOMP(0x218780, Dtor_218780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    for (uint32_t off = 0; off <= 0x14u; off += 4)
        call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, obj + off)});
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00218780

// ===== 0x2187F8 AddMeshTriangles_2187F8 (was 002187f8_AddMeshTriangles_2187F8.cpp) =====
// 0x2187F8 AddMeshTriangles(builder, mesh): turns a mesh's triangles (+4, 8 bytes: three u16 vertex indexes and a
// material; count u16 +0x84; vertices +8, 12 bytes) into polygons for a BSP build. The triangle count is added to
// the total at 0x5C02B8. Each corner goes through the builder's vertex table (builder +4: FindOrAddVertex
// 0x219BB0, AddScaled16 0x21AD10, corners in the order 0, 2, 1); a ring record (0x21B2D8) gets the three corners
// (0x21AE20) and flags builder +0x18 | material << 8 (+0x14). Unless 0x219D08(record, builder +0) rejects it,
// it is pushed on the builder's list (+8, 0x21AFA8); a rejected one is freed (0x21B318). Returns 0, or -1 with
// no mesh or no triangles.
#include "ps2x_decomp.h"
namespace fn_002187f8 {
PS2X_DECOMP(0x2187F8, AddMeshTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t builder = arg(ctx, 0), mesh = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    const int saves[9][2] = {{20, 0xC0}, {16, 0x100}, {17, 0xF0}, {18, 0xE0}, {19, 0xD0}, {21, 0xB0}, {22, 0xA0}, {23, 0x90}, {30, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));

    const uint32_t count = mesh != 0 ? g.ld16(mesh + 0x84u) : 0u;
    if (count == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(0x5C02B8u, g.ld32(0x5C02B8u) + count);
    const uint32_t verts = g.ld32(mesh + 8u);
    uint32_t tri = g.ld32(mesh + 4u);
    const uint32_t corner[3] = {frame.at(0), frame.at(0x10), frame.at(0x20)};
    g.st32(frame.at(0x60), corner[1]);
    // 12-byte copy as the game does it (8 bytes, then a word)
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    for (uint32_t n = count; n != 0; --n, tri += 8u)
    {
        // the corners in the order 0, 2, 1
        const uint32_t order[3] = {0u, 4u, 2u};
        for (int k = 0; k < 3; ++k)
        {
            const uint32_t product = g.ld16(tri + order[k]) * 12u;
            ctx->lo = sext(product);
            ctx->hi = 0;
            copy12(corner[k], verts + product);
        }
        uint32_t id[3];
        for (int k = 0; k < 3; ++k)
            id[k] = call(rdram, ctx, runtime, 0x219BB0u, {g.ld32(builder + 4u), corner[k]}); // FindOrAddVertex
        for (int k = 0; k < 3; ++k)
        {
            const uint32_t at = call(rdram, ctx, runtime, 0x21AD10u, {g.ld32(builder + 4u), id[k]}); // AddScaled16
            copy12(corner[k], at);
        }
        const uint32_t record = call(rdram, ctx, runtime, 0x21B2D8u, {}); // Alloc5_5C02C0
        for (int k = 0; k < 3; ++k)
            call(rdram, ctx, runtime, 0x21AE20u, {record, corner[k], id[k]}); // AddRecordToRing
        g.st32(record + 0x14u, g.ld32(builder + 0x18u) | (static_cast<uint32_t>(g.ld16(tri + 6u)) << 8));
        if (call(rdram, ctx, runtime, 0x219D08u, {record, g.ld32(builder)}) == 0)
            call(rdram, ctx, runtime, 0x21AFA8u, {g.ld32(builder + 8u), record}); // PushFrontC
        else
            call(rdram, ctx, runtime, 0x21B318u, {record}); // free it
    }
    ret(ctx, 0u);
}
} // namespace fn_002187f8

// ===== 0x218A40 BuildWorldSector_218A40 (was 00218a40_BuildWorldSector_218A40.cpp) =====
// 0x218A40 BuildWorldSector(builder): turns a world-import builder into one world sector (0x34 bytes, from
// 0x2023C0 + Clear48_RetObj 0x218748). Allocates (0x202490) and fills the sector's arrays: vertices (copied one by
// one through AddScaled16 0x21AD10) and the extra vertices past them, then normals from the builder's vertex nodes
// (12 bytes and a float, at each node's index); builds the BSP tree (CopyGroupList 0x21B060, BuildBspTree
// 0x219350), then takes every polygon off the builder's list: its flags get the dominant axis of its normal (0 x,
// 1 y, 2 z, plus 3 when that component is negative) in bits 13+, its three vertex indexes (ListNth10 0x21AF08), its
// material written into the vertex slot it is numbered by, and it goes into the tree (InsertPolygonBsp 0x218E00).
// Last the material and triangle arrays are allocated and 0x219B28 finishes. Returns the sector.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00218a40 {
PS2X_DECOMP(0x218A40, BuildWorldSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[4][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    const auto fn = [&](uint32_t addr, std::initializer_list<uint32_t> args) {
        call(rdram, ctx, runtime, addr, args);
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto alloc = [&](uint32_t size) { return fn(0x202490u, {size, 2u}); };
    const auto copy12 = [&](uint32_t to, uint32_t from) { // ldl/ldr + lw, sdl/sdr + sw
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    const auto sector = [&]() { return g.ld32(b + 0x30u); };
    const auto lt = [](uint32_t x, uint32_t y) { return static_cast<int32_t>(x) < static_cast<int32_t>(y); };

    g.st32(b + 0x14u, 0u);
    const uint32_t total = fn(0x21B1B0u, {g.ld32(b + 8u)});  // CountList0C
    const uint32_t numVerts = fn(0x21AD20u, {g.ld32(b + 4u)}); // GetAt13880
    const uint32_t raw = fn(0x2023C0u, {0x34u, 2u});
    g.st32(b + 0x30u, fn(0x218748u, {raw})); // Clear48_RetObj
    g.st32(sector() + 0x1Cu, total);
    g.st32(sector() + 4u, alloc(g.ld32(sector() + 0x1Cu) << 3));
    g.st32(sector() + 0x20u, total - numVerts);
    if (lt(0u, g.ld32(sector() + 0x20u)))
        g.st32(sector() + 8u, alloc(g.ld32(sector() + 0x20u) << 1));
    else
        g.st32(sector() + 0x20u, 0u);
    g.st32(sector() + 0x18u, numVerts);
    g.st32(sector(), alloc(g.ld32(sector() + 0x18u) << 4));
    for (uint32_t i = 0; lt(i, numVerts); ++i)
    {
        if (i != 0)
            setReg(ctx, 6, 1u); // a2 still holds the loop test
        const uint32_t v = fn(0x21AD10u, {g.ld32(b + 4u), i}); // AddScaled16
        copy12(g.ld32(sector()) + i * 16u, v);
        setReg(ctx, 5, g.ld32(v + 8u));
        setReg(ctx, 6, 0u);
    }

    const uint32_t groups = fn(0x21B060u, {g.ld32(b + 8u)}); // CopyGroupList
    const uint32_t tree = fn(0x219350u, {b, groups, 0u});   // BuildBspTree
    const uint32_t numNormals = fn(0x21ACA0u, {g.ld32(b)}); // GetField4
    g.st32(sector() + 0x24u, numNormals);
    g.st32(sector() + 0xCu, alloc(g.ld32(sector() + 0x24u) << 4));
    uint32_t node = g.ld32(g.ld32(b));
    for (uint32_t n = numNormals; lt(0u, n); --n)
    {
        copy12(g.ld32(sector() + 0xCu) + g.ld32(node + 0x14u) * 16u, node);
        g.st32(g.ld32(sector() + 0xCu) + g.ld32(node + 0x14u) * 16u + 0xCu, g.ld32(node + 0xCu));
        node = g.ld32(node + 0x10u);
    }

    g.st32(b + 0x24u, 0u);
    uint32_t tri = g.ld32(sector() + 4u);
    for (uint32_t poly = g.ld32(g.ld32(b + 8u)); poly != 0; poly = g.ld32(g.ld32(b + 8u)))
    {
        fn(0x21AFD8u, {g.ld32(b + 8u), poly}); // ListRemoveC
        g.st16(tri + 6u, g.ld16(g.ld32(poly) + 0x14u));
        const uint32_t normal = g.ld32(poly);
        const uint64_t xy = g.ldu64(normal);
        g.stu64(frame.at(0x10), xy);
        g.st32(frame.at(0x18), g.ld32(normal + 8u));
        const float x = g.ldf(frame.at(0x10)), y = g.ldf(frame.at(0x14)), z = g.ldf(frame.at(0x18));
        // PS2RECOMP-QUIRK: mul.s / c.lt.s with host float rules (rounding, NaN, Inf, denormals)
        const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
        g.stf(frame.at(0), xx);
        g.stf(frame.at(4), yy);
        g.stf(frame.at(8), zz);
        uint32_t axis;
        float major;
        if (lt_s(yy, xx) && lt_s(zz, xx))
            axis = 0, major = x;
        else if (lt_s(yy, xx) || !lt_s(zz, yy))
            axis = 2, major = z;
        else
            axis = 1, major = y;
        if (lt_s(major, 0.0f))
            axis += 3u;
        g.st16(tri + 6u, static_cast<uint16_t>(g.ld16(tri + 6u) | axis << 13));
        setReg64(ctx, 8, xy); // t0 still holds the normal's first 8 bytes
        g.st16(tri, static_cast<uint16_t>(fn(0x21AF08u, {poly, 0u}))); // ListNth10
        g.st16(tri + 2u, static_cast<uint16_t>(fn(0x21AF08u, {poly, 1u})));
        g.st16(tri + 4u, static_cast<uint16_t>(fn(0x21AF08u, {poly, 2u})));
        // the polygon's material goes into the vertex slot it is numbered by (the extra slots past the vertices)
        const uint32_t s = sector(), index = g.ld32(b + 0x24u), nv = g.ld32(s + 0x18u);
        const uint32_t slot = lt(index, nv) ? g.ld32(s) + index * 16u + 0xCu : g.ld32(s + 8u) + (index - nv) * 2u;
        g.st8(slot, g.ld8(poly + 0x14u));
        tri += 8u;
        g.st8(slot + 1u, static_cast<uint8_t>(static_cast<int32_t>(g.ld32(poly + 0x14u)) >> 8));
        fn(0x218E00u, {b, tree, poly, 0u}); // InsertPolygonBsp
        g.st32(b + 0x24u, g.ld32(b + 0x24u) + 1u);
    }

    const uint32_t numMaterials = g.ld32(b + 0x14u);
    g.st32(sector() + 0x28u, g.ld32(b + 0xCu));
    g.st32(sector() + 0x10u, alloc(g.ld32(sector() + 0x28u) << 3));
    g.st32(sector() + 0x2Cu, numMaterials);
    g.st32(sector() + 0x14u, alloc(g.ld32(sector() + 0x2Cu) << 1));
    g.st32(sector() + 0x28u, 0u);
    g.st32(sector() + 0x2Cu, 0u);
    fn(0x219B28u, {b, tree});
    const uint32_t result = sector();
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    ret(ctx, result);
}
} // namespace fn_00218a40

// ===== 0x218E00 InsertPolygonBsp_218E00 (was 00218e00_InsertPolygonBsp_218E00.cpp) =====
// 0x218E00 InsertPolygonBsp(owner, node, poly, side): files a polygon into a BSP tree (nodes: leaf flag +0,
// plane +4, back +8, front +0xC; in a leaf +8 counts and +0xC heads its entries). No node: the polygon is freed
// (0x21B318). A leaf gets a new 8-byte entry from the allocator hook at 0x7310E0 (owner +0x2C, kind 5) holding
// owner +0x24, and both counts (owner +0x14, leaf +8) go up before the polygon is freed. Otherwise
// ClassifyPolygon_21A288 decides: behind (0) goes back, in front (1) goes front, on the plane (2) goes by the
// sign of the plane normal . the polygon's first point (side -1 / 1), and straddling (3) clips a copy
// (0x21AD30, 0x21A468) against the plane and its negation (NegateVec4 0x21AAF8) and files both halves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00218e00 {
PS2X_DECOMP(0x218E00, InsertPolygonBsp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1), poly = arg(ctx, 2), side = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    const int saves[5][2] = {{17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {16, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    if (node == 0)
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x21B318u, {poly})), retVoid(ctx)); // free the polygon
        return;
    }
    if (g.ld32(node) != 0) // a leaf
    {
        const uint32_t entry = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(owner + 0x2Cu), 5u});
        const uint32_t tag = g.ld32(owner + 0x24u);
        g.st32(entry + 4u, tag);
        g.st32(entry, g.ld32(node + 0xCu));
        g.st32(node + 0xCu, entry);
        g.st32(owner + 0x14u, g.ld32(owner + 0x14u) + 1u);
        g.st32(node + 8u, g.ld32(node + 8u) + 1u);
        (static_cast<void>(call(rdram, ctx, runtime, 0x21B318u, {poly, tag})), retVoid(ctx));
        return;
    }

    const int32_t where = static_cast<int32_t>(call(rdram, ctx, runtime, 0x21A288u, {poly, g.ld32(node + 4u)})); // ClassifyPolygon
    switch (where)
    {
    case 0:
        (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 8u), poly, side})), retVoid(ctx));
        return;
    case 1:
        (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 0xCu), poly, side})), retVoid(ctx));
        return;
    case 2:
    {
        // PS2RECOMP-QUIRK: float math (mul.s / add.s) and the compare (c.lt.s) follow host IEEE rules here
        const uint32_t point = g.ld32(poly), plane = g.ld32(node + 4u);
        const float p0 = g.ldf(point), p1 = g.ldf(point + 4u), p2 = g.ldf(point + 8u);
        const float d0 = mul_s(g.ldf(plane), p0), d1 = mul_s(g.ldf(plane + 4u), p1);
        const float d2 = mul_s(g.ldf(plane + 8u), p2);
        const float dot = add_s(add_s(d0, d1), d2);
        ctx->f[0] = dot;
        ctx->f[1] = d2;
        ctx->f[2] = d1;
        ctx->f[3] = p2;
        ctx->f[4] = 0.0f;
        if (lt_s(0.0f, dot))
            (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 0xCu), poly, 1u})), retVoid(ctx));
        else
            (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 8u), poly, 0xFFFFFFFFu})), retVoid(ctx));
        return;
    }
    case 3:
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x21AD30u, {poly}); // CloneRingList
        const uint32_t plane = g.ld32(node + 4u);
        const uint32_t flipped = frame.at(0);
        const uint64_t w0 = g.ldu64(plane), w1 = g.ldu64(plane + 8u), w2 = g.ldu64(plane + 0x10u);
        g.stu64(flipped, w0);
        g.stu64(flipped + 8u, w1);
        g.stu64(flipped + 0x10u, w2);
        setReg64(ctx, 2, w0);
        setReg64(ctx, 5, w1);
        setReg64(ctx, 6, w2);
        call(rdram, ctx, runtime, 0x21AAF8u, {flipped}); // NegateVec4
        call(rdram, ctx, runtime, 0x21A468u, {poly, g.ld32(node + 4u)});
        call(rdram, ctx, runtime, 0x21A468u, {copy, flipped});
        call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 8u), poly, side});
        (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 0xCu), copy, side})), retVoid(ctx));
        return;
    }
    default:
        ret(ctx, where < 0 ? 1u : 3u);
        return;
    }
}
} // namespace fn_00218e00

// ===== 0x219028 FindOrAddSequence (was 00219028_FindOrAddSequence.cpp) =====
// 0x219028 FindOrAddSequence(obj, list, outKind, outIndex): list = {kind +8, chain +0xC (next +0, id u16 +4)}.
// *outKind = kind's low byte. Kind 0: *outIndex = 0. Kind 1: *outIndex = the first id. Else the ids (up to 255) are
// looked up as a run in the id array of obj->+0x30 (array +0x14, count +0x2C; positions 0 .. count - n - 1 are
// tried): *outIndex = where it starts, or, if not there, the count before the ids are appended to the array.
#include "ps2x_decomp.h"
namespace fn_00219028 {
PS2X_DECOMP(0x219028, FindOrAddSequence, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), list = arg(ctx, 1), outKind = arg(ctx, 2), outIndex = arg(ctx, 3);
    const uint32_t kind = g.ld32(list + 8);
    if (kind == 0)
    {
        g.st8(outKind, 0);
        g.st16(outIndex, 0);
        return retVoid(ctx); // v0 untouched
    }
    if (kind == 1)
    {
        g.st8(outKind, 1);
        const uint32_t first = g.ld32(list + 0xC);
        g.st16(outIndex, g.ld16(first + 4));
        return ret(ctx, first);
    }
    g.st8(outKind, g.ld8(list + 8));
    uint16_t ids[255];
    int32_t n = 0;
    for (uint32_t e = g.ld32(list + 0xC); e != 0 && n < 0xFF; e = g.ld32(e))
        ids[n++] = g.ld16(e + 4);
    const uint32_t table = g.ld32(obj + 0x30);
    const int32_t tries = static_cast<int32_t>(g.ld32(table + 0x2C)) - n;
    int32_t found = -1;
    for (int32_t i = 0; i < tries; ++i)
    {
        int32_t k = 0;
        if (n > 0)
        {
            const uint32_t arr = g.ld32(table + 0x14);
            if (g.ld16(arr + static_cast<uint32_t>(i) * 2) == ids[0])
                for (k = 1; k < n && g.ld16(g.ld32(table + 0x14) + static_cast<uint32_t>(i + k) * 2) == ids[k]; ++k)
                {
                }
        }
        if (k == n)
        {
            found = i;
            break;
        }
    }
    if (found != -1)
    {
        g.st16(outIndex, static_cast<uint16_t>(found));
        return ret(ctx, 0xFFFFFFFFu);
    }
    uint32_t v0 = g.ld16(table + 0x2C);
    g.st16(outIndex, static_cast<uint16_t>(v0));
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t t = g.ld32(obj + 0x30);
        g.st16(g.ld32(t + 0x14) + g.ld32(t + 0x2C) * 2, ids[i]);
        const uint32_t t2 = g.ld32(obj + 0x30);
        v0 = g.ld32(t2 + 0x2C) + 1;
        g.st32(t2 + 0x2C, v0);
    }
    ret(ctx, v0);
}
} // namespace fn_00219028

// ===== 0x2191A0 FindOrAddPairEntry_2191A0 (was 002191a0_FindOrAddPairEntry_2191A0.cpp) =====
// 0x2191A0 FindOrAddPairEntry(owner, node, outKind, outIndex): gives a tree node its 8-byte entry in the owner's
// table (+0x30: count +0x28, entries +0x10). No node is kind 0, index 0. A kind-1 node is a sequence
// (FindOrAddSequence 0x219028). Otherwise the entry is {node+4's +0x14 id, then the +8 child's and the +0xC child's
// kinds (bytes +2 / +3) and indexes (+4 / +6)}, made by calling itself on both children (+0xC first). Two children
// with the same kind and index just pass them up; anything else is kind 0 and the index of the same entry in the
// table (from entry 1), else a new one at the end. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_002191a0 {
PS2X_DECOMP(0x2191A0, FindOrAddPairEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1), outKind = arg(ctx, 2), outIndex = arg(ctx, 3);
    const Frame frame(ctx, 0x60);
    const int saves[4][2] = {{16, 0x50}, {17, 0x40}, {18, 0x30}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    if (node == 0)
    {
        g.st8(outKind, 0);
        g.st16(outIndex, 0);
        return retVoid(ctx); // v0 as it came in
    }
    if (g.ld32(node) == 1u)
    {
        call(rdram, ctx, runtime, 0x219028u, {owner, node, outKind, outIndex}); // FindOrAddSequence
        return retVoid(ctx); // v0 from it
    }
    // the entry being built, on the stack: id, kinds of the +8 / +0xC children, their indexes
    const uint32_t e = frame.at(0);
    const uint32_t info = g.ld32(node + 4u);
    g.st16(e, g.ld16(info + 0x14u));
    call(rdram, ctx, runtime, 0x2191A0u, {owner, g.ld32(node + 0xCu), e + 3u, e + 6u});
    call(rdram, ctx, runtime, 0x2191A0u, {owner, g.ld32(node + 8u), e + 2u, e + 4u});

    const uint8_t kindA = g.ld8(e + 2u), kindB = g.ld8(e + 3u);
    if (kindB == kindA && g.ld16(e + 6u) == g.ld16(e + 4u))
    {
        g.st8(outKind, kindA);
        g.st16(outIndex, g.ld16(e + 4u));
        return ret(ctx, g.ld16(e + 6u));
    }
    g.st8(outKind, 0);

    uint32_t table = g.ld32(owner + 0x30u);
    if (1 < static_cast<int32_t>(g.ld32(table + 0x28u)))
    {
        const uint32_t id = g.ld16(e), a = g.ld8(e + 2u), b = g.ld8(e + 3u), ia = g.ld16(e + 4u), ib = g.ld16(e + 6u);
        setReg(ctx, 8, id);
        setReg(ctx, 9, ia);
        setReg(ctx, 10, b);
        setReg(ctx, 11, ib);
        setReg(ctx, 7, a);
        for (uint32_t i = 1; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(table + 0x28u)); ++i)
        {
            const uint32_t at = g.ld32(table + 0x10u) + i * 8u;
            if (g.ld16(at) == id && g.ld16(at + 6u) == ib && g.ld8(at + 3u) == b && g.ld16(at + 4u) == ia &&
                g.ld8(at + 2u) == a)
            {
                g.st16(outIndex, static_cast<uint16_t>(i));
                return ret(ctx, a);
            }
            table = g.ld32(owner + 0x30u);
        }
    }
    table = g.ld32(owner + 0x30u);
    const uint32_t count = g.ld32(table + 0x28u);
    g.st32(table + 0x28u, count + 1u);
    const uint32_t slot = count * 8u + g.ld32(g.ld32(owner + 0x30u) + 0x10u);
    const uint64_t entry = g.ldu64(e);
    g.stu64(slot, entry); // sdl / sdr: any alignment
    g.st16(outIndex, static_cast<uint16_t>(count));
    setReg64(ctx, 2, entry);
    retVoid(ctx);
}
} // namespace fn_002191a0

// ===== 0x219350 BuildBspTree_219350 (was 00219350_BuildBspTree_219350.cpp) =====
// 0x219350 BuildBspTree(builder, polygons, depth): recursive BSP build. Lists of fewer than 15 polygons, or depth
// 20 and over, become a leaf (0x219720). Otherwise the bounding box of all vertices (0x21AEC8 copies vertex n)
// gives the split: the axis of the largest extent, through the box centre. A node from the builder's allocator
// (the function at 0x730FC8 + 0x118, kind 5) gets the plane (0x21AB68 finds or adds it), the polygons are split
// by side (0x21A758) and the old list freed (0x21AF40); the builder's node count goes up and both halves are built
// one level deeper. Returns the node (or the leaf).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00219350 {
PS2X_DECOMP(0x219350, BuildBspTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t builder64 = reg64(ctx, 4), polygons64 = reg64(ctx, 5);
    const uint32_t builder = static_cast<uint32_t>(builder64), polygons = static_cast<uint32_t>(polygons64);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    const uint64_t depth64 = reg64(ctx, 6);
    const Frame frame(ctx, 0x100);
    const int saves[9][2] = {{20, 0xB0}, {21, 0xA0}, {16, 0xF0}, {17, 0xE0}, {18, 0xD0},
                             {19, 0xC0}, {22, 0x90}, {23, 0x80}, {30, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));

    const auto countList = [&](uint64_t list) {
        setReg64(ctx, 4, list);
        call(rdram, ctx, runtime, 0x21B1B0u, {});
        return static_cast<int32_t>(reg64(ctx, 2));
    };
    if (countList(polygons64) < 15 || depth >= 20)
    {
        setReg64(ctx, 4, builder64);
        setReg64(ctx, 5, polygons64);
        setReg64(ctx, 6, depth64);
        call(rdram, ctx, runtime, 0x219720u, {}); // leaf
        return retVoid(ctx);
    }

    const uint32_t boxMin = frame.at(0), boxMax = frame.at(0x10), v = frame.at(0x20), centre = frame.at(0x30);
    const uint32_t normal = frame.at(0x40), front = frame.at(0x50), back = frame.at(0x54);
    g.st32(frame.at(0x58), front);
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };

    // PS2RECOMP-QUIRK: float math and compares (c.lt.s / sub.s / mul.s / add.s / neg.s) round to nearest IEEE
    // here; the EE FPU chops and has no NaN / Inf / denormals
    // bounding box of every vertex
    int32_t seen = 0;
    for (uint32_t poly = g.ld32(polygons); poly != 0; poly = g.ld32(poly + 0xCu))
    {
        const int32_t count = static_cast<int32_t>(g.ld32(poly + 8u));
        for (int32_t i = 0; i < count; ++i, ++seen)
        {
            setReg(ctx, 4, v);
            setReg(ctx, 5, poly);
            setReg(ctx, 6, static_cast<uint32_t>(i));
            call(rdram, ctx, runtime, 0x21AEC8u, {}); // CopyNth12Bytes(v, poly, i)
            if (seen == 0)
            {
                copy12(boxMax, v);
                copy12(boxMin, boxMax);
            }
            for (uint32_t k = 0; k < 12u; k += 4u)
                if (lt_s(g.ldf(v + k), g.ldf(boxMin + k)))
                    g.stf(boxMin + k, g.ldf(v + k));
            for (uint32_t k = 0; k < 12u; k += 4u)
                if (lt_s(g.ldf(boxMax + k), g.ldf(v + k)))
                    g.stf(boxMax + k, g.ldf(v + k));
        }
    }

    // split across the largest extent, through the centre
    const float ex = sub_s(g.ldf(boxMax), g.ldf(boxMin));
    const float ey = sub_s(g.ldf(boxMax + 4u), g.ldf(boxMin + 4u));
    const float ez = sub_s(g.ldf(boxMax + 8u), g.ldf(boxMin + 8u));
    g.stf(v, ex);
    g.stf(v + 4u, ey);
    g.stf(v + 8u, ez);
    const int axis = lt_s(ey, ex) ? (lt_s(ez, ex) ? 0 : 2) : (lt_s(ez, ey) ? 1 : 2);
    g.stf(normal + 0u, axis == 0 ? 1.0f : 0.0f);
    g.stf(normal + 4u, axis == 1 ? 1.0f : 0.0f);
    g.stf(normal + 8u, axis == 2 ? 1.0f : 0.0f);
    copy12(centre, boxMin);
    const float half = 0.5f;
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(centre + k, add_s(g.ldf(centre + k), mul_s(g.ldf(v + k), half)));

    const uint32_t allocator = 0x730FC8u;
    setReg(ctx, 4, g.ld32(builder + 0x28u));
    setReg(ctx, 5, 5u);
    call(rdram, ctx, runtime, g.ld32(allocator + 0x118u), {}); // new node
    const uint64_t node64 = reg64(ctx, 2);
    const uint32_t node = static_cast<uint32_t>(node64);
    g.st32(node, 0u);
    float d = add_s(add_s(mul_s(g.ldf(normal), g.ldf(centre)), mul_s(g.ldf(normal + 4u), g.ldf(centre + 4u))),
                    mul_s(g.ldf(normal + 8u), g.ldf(centre + 8u)));
    ctx->f[12] = neg_s(d);
    setReg(ctx, 4, g.ld32(builder));
    setReg(ctx, 5, normal);
    call(rdram, ctx, runtime, 0x21AB68u, {}); // FindOrAddPoint(planes, normal, -d)
    g.st32(node + 4u, static_cast<uint32_t>(reg64(ctx, 2)));
    countList(polygons64);
    setReg64(ctx, 4, polygons64);
    setReg(ctx, 5, g.ld32(node + 4u));
    setReg(ctx, 6, g.ld32(frame.at(0x58)));
    setReg(ctx, 7, back);
    setReg(ctx, 8, 0u);
    call(rdram, ctx, runtime, 0x21A758u, {}); // PartitionPolygons(polygons, plane, &front, &back, 0)
    countList(sext(g.ld32(front)));
    countList(sext(g.ld32(back)));
    if (polygons64 != 0)
    {
        setReg64(ctx, 4, polygons64);
        setReg(ctx, 5, 3u);
        call(rdram, ctx, runtime, 0x21AF40u, {}); // free the list
    }
    g.st32(builder + 0xCu, g.ld32(builder + 0xCu) + 1u);
    setReg64(ctx, 4, builder64);
    setReg(ctx, 5, g.ld32(front));
    setReg(ctx, 6, static_cast<uint32_t>(depth + 1));
    call(rdram, ctx, runtime, 0x219350u, {});
    g.st32(node + 8u, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg64(ctx, 4, builder64);
    setReg(ctx, 6, static_cast<uint32_t>(depth + 1));
    setReg(ctx, 5, g.ld32(back));
    call(rdram, ctx, runtime, 0x219350u, {});
    g.st32(node + 0xCu, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg64(ctx, 2, node64);
    retVoid(ctx);
}
} // namespace fn_00219350

// ===== 0x219720 BuildBspNode_219720 (was 00219720_BuildBspNode_219720.cpp) =====
// 0x219720 BuildBspNode(builder, polys, depth): builds a BSP tree from a polygon list (CountList0C 0x21B1B0;
// nodes linked by +0xC, plane key +0). An empty list or depth 50 gives a leaf (16 bytes from the hook at 0x7310E0
// with builder +0x28 and kind 5: {1, 0, 0, 0}; builder +0x10 counts them) after freeing the list (0x21AF40, 3).
// Otherwise the list is sorted (0x21B1E0), the area of the polygons on each plane added up (PolygonArea
// 0x21A130, up to 49 planes), and the plane with the most area splits the list (0x21A758 into back / front lists
// on the stack) under a new node {0, plane, back, front} (builder +0xC counts them), built down both sides.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00219720 {
PS2X_DECOMP(0x219720, BuildBspNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t builder = arg(ctx, 0), polys = arg(ctx, 1);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    const Frame frame(ctx, 0x250);
    const int saves[9][2] = {{19, 0x210}, {21, 0x1F0}, {16, 0x240}, {17, 0x230}, {18, 0x220}, {20, 0x200}, {22, 0x1E0}, {23, 0x1D0}, {30, 0x1C0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x1B0), reg64(ctx, 31));

    const uint32_t count = call(rdram, ctx, runtime, 0x21B1B0u, {polys}); // CountList0C
    if (depth >= 50 || count == 0)
    {
        call(rdram, ctx, runtime, 0x21B1B0u, {polys});
        if (polys != 0)
            call(rdram, ctx, runtime, 0x21AF40u, {polys, 3u}); // DtorList21B318
        const uint32_t leaf = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(builder + 0x28u), 5u});
        g.st32(leaf + 4u, 0u);
        g.st32(leaf, 1u);
        g.st32(leaf + 0xCu, 0u);
        g.st32(leaf + 8u, 0u);
        g.st32(builder + 0x10u, g.ld32(builder + 0x10u) + 1u);
        ret(ctx, leaf);
        return;
    }

    call(rdram, ctx, runtime, 0x21B1E0u, {polys}); // SortListByKey
    const uint32_t keys = frame.at(0), areas = frame.at(0xD0);
    int32_t planes = 0;
    for (uint32_t p = g.ld32(polys); p != 0;)
    {
        const uint32_t key = g.ld32(p);
        g.st32(keys + static_cast<uint32_t>(planes) * 4u, key);
        g.st32(areas + static_cast<uint32_t>(planes) * 4u, 0u);
        int32_t at = 0;
        while (g.ld32(keys + static_cast<uint32_t>(at) * 4u) != key)
            ++at;
        if (at == planes)
            ++planes;
        call(rdram, ctx, runtime, 0x21A130u, {p}); // PolygonArea, in f0
        // PS2RECOMP-QUIRK: float math (add.s) and compares (c.lt.s) follow host IEEE rules here
        g.stf(areas + static_cast<uint32_t>(at) * 4u, add_s(g.ldf(areas + static_cast<uint32_t>(at) * 4u), ctx->f[0]));
        ctx->f[1] = g.ldf(areas + static_cast<uint32_t>(at) * 4u);
        p = g.ld32(p + 0xCu);
        if (p == 0 || planes >= 49)
            break;
    }
    int32_t best = 0;
    float most = g.ldf(areas);
    for (int32_t k = 1; k < planes; ++k)
    {
        ctx->f[0] = g.ldf(areas + static_cast<uint32_t>(k) * 4u);
        if (lt_s(most, ctx->f[0]))
        {
            most = ctx->f[0];
            best = k;
        }
    }
    ctx->f[1] = most;
    const uint32_t plane = g.ld32(keys + static_cast<uint32_t>(best) * 4u);
    setReg(ctx, 6, keys + static_cast<uint32_t>(best) * 4u);
    const uint32_t node = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(builder + 0x28u), 5u});
    g.st32(node, 0u);
    g.st32(builder + 0xCu, g.ld32(builder + 0xCu) + 1u);
    g.st32(node + 4u, plane);
    const uint32_t back = frame.at(0x1A0), front = frame.at(0x1A4);
    call(rdram, ctx, runtime, 0x21A758u, {polys, plane, back, front, 1u}); // split by the plane
    if (polys != 0)
        call(rdram, ctx, runtime, 0x21AF40u, {polys, 3u});
    g.st32(node + 8u, call(rdram, ctx, runtime, 0x219720u, {builder, g.ld32(back), static_cast<uint32_t>(depth + 1)}));
    g.st32(node + 0xCu, call(rdram, ctx, runtime, 0x219720u, {builder, g.ld32(front), static_cast<uint32_t>(depth + 1)}));
    ret(ctx, node);
}
} // namespace fn_00219720

// ===== 0x219978 CreateParts_219978 (was 00219978_CreateParts_219978.cpp) =====
// 0x219978 CreateParts_219978(obj): builds obj's parts, each allocated with 0x2023C0(size, 2) and then constructed:
// +0 = 0x21AB30(8 bytes), +8 = 0x21AF30(8 bytes), +4 = 0x21ACA8(0x13884 bytes); clears +0xC and +0x10; makes two
// pools with 0x24C310(0x10 / 8, 0x80, 4, 5) at +0x28 and +0x2C; clears +0x18 and +0x14; then 0x21AA50().
// Returns obj.
#include "ps2x_decomp.h"
namespace fn_00219978 {
PS2X_DECOMP(0x219978, CreateParts_219978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto construct = [&](uint32_t size, uint32_t ctor)
    { return call(rdram, ctx, runtime, ctor, {call(rdram, ctx, runtime, 0x2023C0u, {size, 2u})}); };
    g.st32(obj + 0x0u, construct(8u, 0x21AB30u));
    g.st32(obj + 0x8u, construct(8u, 0x21AF30u));
    const uint32_t big = construct(0x13884u, 0x21ACA8u);
    g.st32(obj + 0xCu, 0);
    g.st32(obj + 0x10u, 0);
    g.st32(obj + 0x4u, big);
    g.st32(obj + 0x28u, call(rdram, ctx, runtime, 0x24C310u, {0x10u, 0x80u, 4u, 5u}));
    const uint32_t pool = call(rdram, ctx, runtime, 0x24C310u, {8u, 0x80u, 4u, 5u});
    g.st32(obj + 0x18u, 0);
    g.st32(obj + 0x14u, 0);
    g.st32(obj + 0x2Cu, pool);
    call(rdram, ctx, runtime, 0x21AA50u, {});
    ret(ctx, obj);
}
} // namespace fn_00219978

// ===== 0x219A30 Dtor_219A30 (was 00219a30_Dtor_219A30.cpp) =====
// 0x219A30 Dtor_219A30(obj, flags): destroys the parts at +0 (0x21AB40), +8 (0x21AF40) and +4 (0x21ACE8), each
// with flags 3 and only when set, releases +0x28 and +0x2C with 0x24C418, calls 0x21AAB8, and frees obj with
// 0x2022E0 when flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"
namespace fn_00219a30 {
PS2X_DECOMP(0x219A30, Dtor_219A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    if (const uint32_t part = g.ld32(obj + 0x0u))
        call(rdram, ctx, runtime, 0x21AB40u, {part, 3u});
    if (const uint32_t part = g.ld32(obj + 0x8u))
        call(rdram, ctx, runtime, 0x21AF40u, {part, 3u});
    if (const uint32_t part = g.ld32(obj + 0x4u))
        call(rdram, ctx, runtime, 0x21ACE8u, {part, 3u});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(obj + 0x28u)});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(obj + 0x2Cu)});
    call(rdram, ctx, runtime, 0x21AAB8u, {});
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
} // namespace fn_00219a30

// ===== 0x219AC0 Call2187F8Swapped (was 00219ac0_Call2187F8Swapped.cpp) =====
// 0x219AC0 Call2187F8Swapped(a, b): 0x2187F8(b, a); returns a.
#include "ps2x_decomp.h"
namespace fn_00219ac0 {
PS2X_DECOMP(0x219AC0, Call2187F8Swapped, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2187F8u, {b, a});
    ret(ctx, a);
}
} // namespace fn_00219ac0

// ===== 0x219AF0 Start25CBC8_219AC0 (was 00219af0_Start25CBC8_219AC0.cpp) =====
// 0x219AF0 Start25CBC8_219AC0(obj, a, b): obj+0x18 = b, then 0x25CBC8(a, 0x219AC0, obj); returns 0.
#include "ps2x_decomp.h"
namespace fn_00219af0 {
PS2X_DECOMP(0x219AF0, Start25CBC8_219AC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(obj) + 0x18u, arg(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, 0x219AC0u);
    setReg64(ctx, 6, obj);
    call(rdram, ctx, runtime, 0x25CBC8u);
    ret(ctx, 0);
}
} // namespace fn_00219af0

// ===== 0x219B28 GetPair2191A0 (was 00219b28_GetPair2191A0.cpp) =====
// 0x219B28 GetPair2191A0(obj, src): (obj+0x30)+0x28 = 1; builds 8 bytes on the stack: halfword (src+4)+0x14 at 0,
// then 0x2191A0(obj, src+0xC, sp+3, sp+6) and 0x2191A0(obj, src+8, sp+2, sp+4) fill the rest; copies them to
// ((obj+0x30)+0x10) and returns them (64-bit). (0x40-byte frame: return address +0x10, s1 +0x20, s0 +0x30.)
#include "ps2x_decomp.h"
namespace fn_00219b28 {
PS2X_DECOMP(0x219B28, GetPair2191A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    Frame f(ctx, 0x40);
    auto save128 = [&](uint32_t at, int r) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(at, q[0]);
        g.st64(at + 8u, q[1]);
    };
    save128(f.at(0x30), 16);
    save128(f.at(0x20), 17);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(g.ld32(o + 0x30u) + 0x28u, 1);
    const uint32_t v1 = g.ld32(src + 4u);
    setReg(ctx, 5, g.ld32(src + 0xCu));
    g.st16(f.at(0), g.ld16(v1 + 0x14u));
    setReg(ctx, 6, f.at(0) | 3u);
    setReg(ctx, 7, f.at(0) | 6u);
    call(rdram, ctx, runtime, 0x2191A0u);
    setReg(ctx, 5, g.ld32(src + 8u));
    setReg64(ctx, 4, a0);
    setReg(ctx, 6, f.at(0) | 2u);
    setReg(ctx, 7, f.at(0) | 4u);
    call(rdram, ctx, runtime, 0x2191A0u);
    const uint32_t dst = g.ld32(g.ld32(o + 0x30u) + 0x10u);
    uint8_t b[8];
    uint64_t v = 0;
    for (uint32_t i = 0; i < 8; ++i)
    {
        b[i] = g.ld8(f.at(0) + i);
        v |= static_cast<uint64_t>(b[i]) << (8 * i);
    }
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(dst + i, b[i]);
    setReg64(ctx, 2, v);
    retVoid(ctx);
}
} // namespace fn_00219b28

// ===== 0x219BB0 FindOrAddVertex_219BB0 (was 00219bb0_FindOrAddVertex_219BB0.cpp) =====
// 0x219BB0 FindOrAddVertex(table, pos): rounds the position to thousandths ((int)(v * 1000 + 0.5) / 1000, each
// component) and looks for it among the table's 0x10-byte entries (count at +0x13880, exact float compares). Returns
// its index, or adds it at the end and returns the new index. A leaf with the rounded position on the stack.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00219bb0 {
PS2X_DECOMP(0x219BB0, FindOrAddVertex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x10);

    // PS2RECOMP-QUIRK: mul.s / add.s / cvt.w.s / cvt.s.w / div.s and c.eq.s go through the recompiler's FPU helpers.
    const float k1000 = fbits(0x447A0000u), half = fbits(0x3F000000u);
    const auto round = [&](float v) { return div_s(cvtsw(cvtws(add_s(mul_s(v, k1000), half))), k1000); };
    const float x = round(g.ldf(pos)), y = round(g.ldf(pos + 4u)), z = round(g.ldf(pos + 8u));
    const uint32_t at = frame.at(0);
    g.stf(at + 8u, z);
    g.stf(at, x);
    g.stf(at + 4u, y);

    const uint32_t countAt = table + 0x13880u;
    const int32_t count = static_cast<int32_t>(g.ld32(countAt));
    float last = z;
    int32_t i = 0;
    for (uint32_t e = table; i < count; ++i, e += 0x10u)
    {
        last = g.ldf(e);
        bool same = eq_s(x, last);
        if (same)
        {
            last = g.ldf(e + 4u);
            same = eq_s(y, last);
            if (same)
            {
                last = g.ldf(e + 8u);
                same = eq_s(z, last);
            }
        }
        setCC(ctx, same);
        if (same)
        {
            ctx->f[0] = last;
            ret(ctx, static_cast<uint32_t>(i));
            return;
        }
    }
    g.st32(countAt, g.ld32(countAt) + 1u);
    const uint32_t to = static_cast<uint32_t>(i) * 0x10u + table;
    g.st64(to, g.ld64(at)); // ldl / ldr, sdl / sdr
    g.st32(to + 8u, g.ld32(at + 8u));
    ctx->f[0] = last;
    ret(ctx, static_cast<uint32_t>(i));
}
} // namespace fn_00219bb0

// ===== 0x219D08 ComputePolygonPlane_219D08 (was 00219d08_ComputePolygonPlane_219D08.cpp) =====
// 0x219D08 ComputePolygonPlane(polygon, planes): finds the plane of a polygon and links it to a shared plane.
// Polygon: 0x0 plane, 0x4 first vertex (vertex: 0x0 position, 0x10 next, a ring), 0x8 vertex count.
// Returns -1 with no vertices, -2 with fewer than 3. For each vertex the cross product of (next - next2) and
// (vertex - next2) is taken; the longest one, normalised, is the plane normal, and the vertex average gives the
// distance. The "summed" normal is only ever the last non-zero cross product, normalised and doubled (the game
// overwrites instead of adding); it and the normal must be non-zero or the result is -3. A plane in the list
// (0x0 head, 0x4 count; plane: 0x0 normal, 0xC distance, 0x10 next, 0x14 index) with nearly the same distance
// (squared difference under 1e-4) and normal (squared distance under 1e-6) is reused; otherwise a new one comes from
// the allocator (the function at 0x730FC8 + 0x118, kind 5) and goes on the front of the list. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00219d08 {
PS2X_DECOMP(0x219D08, ComputePolygonPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t polygon = arg(ctx, 0), planes = arg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    const int saves[6][2] = {{19, 0x90}, {20, 0x80}, {17, 0xB0}, {18, 0xA0}, {21, 0x70}, {16, 0xC0}};
    for (int k = 0; k < 6; ++k)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(saves[k][1]))), &ctx->r[saves[k][0]], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    g.stf(frame.at(0xE0), ctx->f[22]);
    g.stf(frame.at(0xD8), ctx->f[21]);
    g.stf(frame.at(0xD0), ctx->f[20]);

    uint32_t vertex = g.ld32(polygon + 4u);
    if (vertex == 0)
        return ret(ctx, static_cast<uint32_t>(-1));
    if (static_cast<int32_t>(g.ld32(polygon + 8u)) < 3)
        return ret(ctx, static_cast<uint32_t>(-2));

    const uint32_t sum = frame.at(0), best = frame.at(0x10), centre = frame.at(0x20);
    const uint32_t edgeA = frame.at(0x30), edgeB = frame.at(0x40), cross = frame.at(0x50);
    const auto memset12 = [&](uint32_t p) {
        setReg(ctx, 4, p);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0xCu);
        call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(p, 0, 12)
    };
    const auto normalize = [&](uint32_t p) {
        setReg(ctx, 4, p);
        setReg(ctx, 5, p);
        call(rdram, ctx, runtime, 0x24EA20u, {}); // Vec3Normalize(p, p)
    };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };

    // PS2RECOMP-QUIRK: float math and compares (add.s / sub.s / mul.s / div.s / neg.s / c.lt.s / c.eq.s / cvt.s.w)
    // round to nearest IEEE here; the EE FPU chops and has no NaN / Inf / denormals
    float longest = fbits(0xBF800000u); // -1
    memset12(sum);
    memset12(best);
    memset12(centre);
    const float zero = 0.0f;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(polygon + 8u)); ++i)
    {
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(centre + k, add_s(g.ldf(centre + k), g.ldf(vertex + k)));
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const uint32_t next = g.ld32(vertex + 0x10u);
            g.stf(edgeA + k, sub_s(g.ldf(next + k), g.ldf(g.ld32(next + 0x10u) + k)));
        }
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(edgeB + k, sub_s(g.ldf(vertex + k), g.ldf(g.ld32(g.ld32(vertex + 0x10u) + 0x10u) + k)));
        const float ax = g.ldf(edgeA), ay = g.ldf(edgeA + 4u), az = g.ldf(edgeA + 8u);
        const float bx = g.ldf(edgeB), by = g.ldf(edgeB + 4u), bz = g.ldf(edgeB + 8u);
        g.stf(cross + 8u, sub_s(mul_s(ax, by), mul_s(ay, bx)));
        g.stf(cross + 4u, sub_s(mul_s(az, bx), mul_s(ax, bz)));
        g.stf(cross + 0u, sub_s(mul_s(ay, bz), mul_s(az, by)));
        setReg(ctx, 4, cross);
        call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length(cross)
        const float length = ctx->f[0];
        if (lt_s(zero, length))
        {
            if (lt_s(longest, length))
            {
                longest = length;
                copy12(best, cross);
                normalize(best);
            }
            if (lt_s(zero, length))
            {
                normalize(cross);
                for (uint32_t k = 0; k < 12u; k += 4u)
                    g.stf(sum + k, add_s(g.ldf(cross + k), g.ldf(cross + k)));
            }
        }
        vertex = g.ld32(vertex + 0x10u);
    }
    normalize(sum);

    const auto lengthSq = [&](uint32_t p) {
        const float x = g.ldf(p), y = g.ldf(p + 4u), z = g.ldf(p + 8u);
        return add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z));
    };
    const float sumSq = lengthSq(sum);
    if (eq_s(sumSq, zero))
    {
        ctx->f[0] = sumSq;
        return ret(ctx, static_cast<uint32_t>(-3));
    }
    const float bestSq = lengthSq(best);
    if (eq_s(bestSq, zero))
    {
        ctx->f[0] = bestSq;
        return ret(ctx, static_cast<uint32_t>(-3));
    }

    const float inverse = div_s(1.0f, cvtsw(static_cast<int32_t>(g.ld32(polygon + 8u))));
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(centre + k, mul_s(g.ldf(centre + k), inverse));
    const float nx = g.ldf(best), ny = g.ldf(best + 4u), nz = g.ldf(best + 8u);
    const float distance = neg_s(add_s(add_s(mul_s(nx, g.ldf(centre)), mul_s(ny, g.ldf(centre + 4u))),
                                       mul_s(nz, g.ldf(centre + 8u))));

    // reuse a plane that is nearly the same
    for (uint32_t plane = g.ld32(planes); plane != 0; plane = g.ld32(plane + 0x10u))
    {
        float dd = sub_s(distance, g.ldf(plane + 0xCu));
        dd = mul_s(dd, dd);
        if (!lt_s(dd, fbits(0x38D1B717u))) // 1e-4
            continue;
        const float dx = sub_s(nx, g.ldf(plane)), dy = sub_s(ny, g.ldf(plane + 4u)), dz = sub_s(nz, g.ldf(plane + 8u));
        g.stf(edgeA, dx);
        g.stf(edgeA + 4u, dy);
        g.stf(edgeA + 8u, dz);
        const float dz2 = mul_s(dz, dz);
        ctx->f[0] = dz2;
        if (lt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), dz2), fbits(0x358637BEu))) // 1e-6
        {
            g.st32(polygon, plane);
            return ret(ctx, 0u);
        }
    }

    // a new plane on the front of the list
    setReg(ctx, 4, g.ld32(0x5C02C4u));
    setReg(ctx, 5, 5u);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x118u), {});
    const uint32_t plane = static_cast<uint32_t>(reg64(ctx, 2));
    copy12(plane, best);
    g.stf(plane + 0xCu, distance);
    g.st32(plane + 0x10u, g.ld32(planes));
    g.st32(plane + 0x14u, g.ld32(planes + 4u));
    g.st32(planes, plane);
    g.st32(planes + 4u, g.ld32(planes + 4u) + 1u);
    g.st32(polygon, plane);
    return ret(ctx, 0u);
}
} // namespace fn_00219d08

// ===== 0x21A130 PolygonArea_24EAA0 (was 0021a130_PolygonArea_24EAA0.cpp) =====
// 0x21A130 PolygonArea_24EAA0(poly): area of the polygon {+4 first vertex, +8 count; vertices {x, y, z} linked by
// +0x10}: 0 when there is no vertex or fewer than 3; else the sum over the fan triangles of 0.5 * 0x24EAA0(&cross)
// (vector length), cross = (b - a) x (c - a) kept on the stack. Returned in f0.
// (0x90-byte frame: edges at +0 / +0x10, cross at +0x20, return address +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0021a130 {
PS2X_DECOMP(0x21A130, PolygonArea_24EAA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0);
    Frame f(ctx, 0x90);
    auto save128 = [&](uint32_t at, int r) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(at, q[0]);
        g.st64(at + 8u, q[1]);
    };
    save128(f.at(0x60), 17);
    save128(f.at(0x40), 19);
    save128(f.at(0x50), 18);
    g.st64(f.at(0x30), reg64(ctx, 31));
    save128(f.at(0x70), 16);
    const uint32_t a = g.ld32(poly + 4u);
    ctx->f[0] = 0.0f;
    if (a == 0)
        return retVoid(ctx);
    if (static_cast<int32_t>(g.ld32(poly + 8u)) < 3)
        return ret(ctx, g.ld32(poly + 8u) - 2u); // count - 2, from the branch's delay slot
    uint32_t b = g.ld32(a + 0x10u);
    float area = 0.0f;
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(poly + 8u)) - 2;)
    {
        const float e1x = FPU_SUB_S(g.ldf(b), g.ldf(a));
        g.stf(f.at(0), e1x);
        const float e1y = FPU_SUB_S(g.ldf(b + 4u), g.ldf(a + 4u));
        g.stf(f.at(4), e1y);
        const float e1z = FPU_SUB_S(g.ldf(b + 8u), g.ldf(a + 8u));
        g.stf(f.at(8), e1z);
        const float e2x = FPU_SUB_S(g.ldf(g.ld32(b + 0x10u)), g.ldf(a));
        g.stf(f.at(0x10), e2x);
        const float e2y = FPU_SUB_S(g.ldf(g.ld32(b + 0x10u) + 4u), g.ldf(a + 4u));
        g.stf(f.at(0x14), e2y);
        const float e2z = FPU_SUB_S(g.ldf(g.ld32(b + 0x10u) + 8u), g.ldf(a + 8u));
        g.stf(f.at(0x18), e2z);
        const float cz = FPU_SUB_S(FPU_MUL_S(e1x, e2y), FPU_MUL_S(e1y, e2x));
        const float cy = FPU_SUB_S(FPU_MUL_S(e1z, e2x), FPU_MUL_S(e1x, e2z));
        const float cx = FPU_SUB_S(FPU_MUL_S(e1y, e2z), FPU_MUL_S(e1z, e2y));
        g.stf(f.at(0x28), cz);
        g.stf(f.at(0x24), cy);
        g.stf(f.at(0x20), cx);
        setReg(ctx, 4, f.at(0x20));
        call(rdram, ctx, runtime, 0x24EAA0u);
        ++k;
        area = FPU_ADD_S(area, FPU_MUL_S(ctx->f[0], 0.5f));
        b = g.ld32(b + 0x10u);
    }
    ctx->f[0] = area;
    ret(ctx, 0);
}
} // namespace fn_0021a130

// ===== 0x21A288 ClassifyPolygon_21A288 (was 0021a288_ClassifyPolygon_21A288.cpp) =====
// 0x21A288 ClassifyPolygon(poly, plane): where a polygon (plane +0, vertex list +4 linked through +0x10, count +8)
// lies against a plane (normal +0..+8, d +0xC). Its own plane is 2 (on it). Each vertex's distance counts as on
// (squared under 1e-4), in front or behind, and is also tested against +-0.01. All on: 2 when the planes are within
// 0.99 of parallel either way, else as below. Only in front (and on) is 0, only behind is 1; otherwise none behind
// is 0, none in front 1, every vertex above -0.01 is 0, every vertex below +0.01 is 1, and anything else 3.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0021a288 {
PS2X_DECOMP(0x21A288, ClassifyPolygon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), plane = arg(ctx, 1);
    const uint32_t own = g.ld32(poly);
    uint32_t v = g.ld32(poly + 4u);
    if (plane == own)
        return ret(ctx, 2u);

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s) and compares (c.lt.s) round and compare by host IEEE
    // rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const float nx = g.ldf(plane), ny = g.ldf(plane + 4u), nz = g.ldf(plane + 8u);
    const float dot = add_s(add_s(mul_s(nx, g.ldf(own)), mul_s(ny, g.ldf(own + 4u))), mul_s(nz, g.ldf(own + 8u)));
    bool parallel = lt_s(fbits(0x3F7D70A4u), dot); // 0.99
    const float minus99 = fbits(0xBF7D70A4u);
    if (lt_s(dot, minus99))
        parallel = true;
    ctx->f[0] = minus99;

    uint32_t flags = 0, front = 0, behind = 0, pastLow = 0, pastHigh = 0, n = 0;
    int32_t count = static_cast<int32_t>(g.ld32(poly + 8u));
    if (count > 0)
    {
        const float d = g.ldf(plane + 0xCu), zero = 0.0f, onEps = fbits(0x38D1B717u), slab = fbits(0x3C23D70Au);
        for (; count != 0; --count, v = g.ld32(v + 0x10u))
        {
            const float dist =
                add_s(add_s(add_s(mul_s(g.ldf(v), nx), mul_s(g.ldf(v + 4u), ny)), mul_s(g.ldf(v + 8u), nz)), d);
            if (lt_s(zero, dist))
                ++front;
            if (lt_s(dist, zero))
                ++behind;
            if (lt_s(mul_s(dist, dist), onEps))
                flags |= 1u; // on
            else if (lt_s(zero, dist))
                flags |= 2u;
            else
                flags |= 4u;
            ++n;
            if (lt_s(zero, add_s(dist, slab)))
                ++pastLow;
            const float high = sub_s(dist, slab);
            ctx->f[0] = high;
            if (lt_s(high, zero))
                ++pastHigh;
        }
    }
    if (flags == 1u && parallel)
        return ret(ctx, 2u);
    flags &= 6u;
    if (flags == 2u)
        return ret(ctx, 0u);
    if (flags == 4u)
        return ret(ctx, 1u);
    if (behind == 0)
        return ret(ctx, 0u);
    if (front == 0)
        return ret(ctx, 1u);
    if (pastLow == n)
        return ret(ctx, 0u);
    ret(ctx, pastHigh == n ? 1u : 3u);
}
} // namespace fn_0021a288

// ===== 0x21A468 ClipPolygonBehind_21A468 (was 0021a468_ClipPolygonBehind_21A468.cpp) =====
// 0x21A468 ClipPolygonBehind(poly, plane): clips a polygon (+4 first vertex of a circular list linked by +0x10,
// +8 vertex count; vertices x, y, z, +0xC flag) against a plane (normal, d), keeping what is in front. Each side
// is 0 on the plane (distance squared at most 1e-4), 1 in front, 2 behind. An edge that crosses gets a new vertex
// (0x21B348, flag -1) at the crossing; then the vertices behind are unlinked and freed (0x21B378). Returns 0, -1
// when the polygon has no vertices, -2 when a new vertex cannot be had.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0021a468 {
PS2X_DECOMP(0x21A468, ClipPolygonBehind, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), plane = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    for (uint32_t k = 0; k < 4; ++k)
        g.stf(frame.at(0x80u + k * 8u), ctx->f[20 + k]);

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s / div.s) and compares (c.lt.s) round and compare by host
    // IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const float eps = fbits(0x38D1B717u); // 1e-4
    const auto side = [&](float d) { return lt_s(eps, mul_s(d, d)) ? (lt_s(0.0f, d) ? 1u : 2u) : 0u; };
    // n.x * v.x + n.y * v.y + n.z * v.z (the sum before d, as the game leaves it in f0)
    const auto dot = [&](uint32_t v) {
        return add_s(add_s(mul_s(g.ldf(v), g.ldf(plane)), mul_s(g.ldf(v + 4u), g.ldf(plane + 4u))),
                     mul_s(g.ldf(v + 8u), g.ldf(plane + 8u)));
    };

    uint32_t cur = g.ld32(poly + 4u);
    if (cur == 0)
        return ret(ctx, static_cast<uint32_t>(-1));

    // cut every edge that crosses
    int32_t count = static_cast<int32_t>(g.ld32(poly + 8u));
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            const uint32_t next = g.ld32(cur + 0x10u);
            const float da = add_s(dot(cur), g.ldf(plane + 0xCu));
            const uint32_t sa = side(da);
            const float sum = dot(next);
            const float db = add_s(sum, g.ldf(plane + 0xCu));
            const uint32_t sb = side(db);
            ctx->f[0] = sum;
            if ((sa | sb) == 3)
            {
                call(rdram, ctx, runtime, 0x21B348u, {}); // new vertex
                const uint32_t v = static_cast<uint32_t>(reg64(ctx, 2));
                setReg(ctx, 4, v);
                if (v == 0)
                    return ret(ctx, static_cast<uint32_t>(-2));
                g.st32(v + 0x10u, next);
                g.st32(cur + 0x10u, v);
                const float t = div_s(db, sub_s(db, da));
                g.st32(poly + 8u, g.ld32(poly + 8u) + 1u);
                float last = 0.0f;
                for (uint32_t k = 0; k < 3; ++k)
                {
                    const float b = g.ldf(next + k * 4u);
                    last = mul_s(sub_s(g.ldf(cur + k * 4u), b), t);
                    g.stf(v + k * 4u, add_s(b, last));
                    if (k == 1)
                        g.st32(v + 0xCu, static_cast<uint32_t>(-1));
                }
                ctx->f[0] = last;
            }
            count = static_cast<int32_t>(g.ld32(poly + 8u));
            ++i;
            cur = g.ld32(cur + 0x10u);
        } while (i < count);
    }

    // unlink and free the vertices behind
    int32_t removed = 0;
    if (count > 0)
    {
        int32_t i = 0;
        uint32_t v = g.ld32(cur + 0x10u);
        for (;;)
        {
            const float d = add_s(dot(v), g.ldf(plane + 0xCu));
            ctx->f[0] = mul_s(d, d);
            setReg(ctx, 4, v);
            if (side(d) == 2)
            {
                g.st32(cur + 0x10u, g.ld32(v + 0x10u));
                call(rdram, ctx, runtime, 0x21B378u, {}); // free the vertex
                if (g.ld32(poly + 4u) == v)
                    g.st32(poly + 4u, cur);
                ++removed;
                count = static_cast<int32_t>(g.ld32(poly + 8u));
                if (++i >= count)
                    break;
                v = g.ld32(cur + 0x10u);
            }
            else
            {
                cur = v;
                if (++i >= count)
                    break;
                v = g.ld32(cur + 0x10u);
            }
        }
    }
    g.st32(poly + 8u, static_cast<uint32_t>(count - removed));
    ret(ctx, 0u);
}
} // namespace fn_0021a468

// ===== 0x21A758 PartitionPolygons_21A758 (was 0021a758_PartitionPolygons_21A758.cpp) =====
// 0x21A758 PartitionPolygons(list, plane, outA, outB, freeOn): sorts a polygon list (+0 head linked by +0xC, +4
// count) by ClassifyPolygon 0x21A288 against the plane into two new lists (8 bytes from 0x2023C0, stored at outA /
// outB): 0 goes to A, 1 to B, 2 (on the plane) to A or, with freeOn, is freed (0x21B318); 3 (straddling) is copied
// (0x21B2D8; vertices from 0x21B348 in a fresh circular list), the original clipped by the plane and the copy by
// the negated plane (0x21A468), then the original goes to A and the copy to B. Returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0021a758 {
PS2X_DECOMP(0x21A758, PartitionPolygons, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), plane = arg(ctx, 1), outA = arg(ctx, 2), outB = arg(ctx, 3);
    const uint32_t freeOn = arg(ctx, 4);
    const Frame frame(ctx, 0xD0);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    g.st32(frame.at(0x20), freeOn);
    const uint32_t flipped = frame.at(0);

    // the two new lists
    setReg(ctx, 4, 8);
    setReg(ctx, 5, 2);
    call(rdram, ctx, runtime, 0x2023C0u, {});
    uint32_t l = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(outA, l);
    g.st32(l + 4u, 0);
    g.st32(l + 0u, 0);
    call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    l = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(outB, l);
    g.st32(l + 4u, 0);
    g.st32(l + 0u, 0);

    // push a polygon on the list at out (when there is one)
    const auto push = [&](uint32_t out, uint32_t p) {
        const uint32_t dst = g.ld32(out);
        if (p == 0)
            return;
        g.st32(p + 0xCu, g.ld32(dst));
        g.st32(dst, p);
        g.st32(dst + 4u, g.ld32(dst + 4u) + 1u);
    };

    while (g.ld32(list) != 0)
    {
        const uint32_t p = g.ld32(list);
        if (p != 0)
        {
            g.st32(list, g.ld32(p + 0xCu));
            g.st32(p + 0xCu, 0);
            g.st32(list + 4u, g.ld32(list + 4u) - 1u);
        }
        call(rdram, ctx, runtime, 0x21A288u, {p, plane}); // ClassifyPolygon
        const int32_t where = static_cast<int32_t>(reg64(ctx, 2));
        if (where == 0)
            push(outA, p);
        else if (where == 1)
            push(outB, p);
        else if (where == 2)
        {
            if (g.ld32(frame.at(0x20)) != 0)
                call(rdram, ctx, runtime, 0x21B318u, {p}); // free it
            else
                push(outA, p);
        }
        else if (where == 3)
        {
            call(rdram, ctx, runtime, 0x21B2D8u); // a new polygon
            const uint32_t copy = static_cast<uint32_t>(reg64(ctx, 2));
            uint32_t other = 0;
            if (copy != 0)
            {
                g.st32(copy + 8u, g.ld32(p + 8u));
                g.st32(copy + 0u, g.ld32(p + 0u));
                g.st32(copy + 0x14u, g.ld32(p + 0x14u));
                other = copy;
                uint32_t v = g.ld32(p + 4u), prev = 0;
                for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(p + 8u)); ++i, v = g.ld32(v + 0x10u))
                {
                    call(rdram, ctx, runtime, 0x21B348u); // a new vertex
                    const uint32_t nv = static_cast<uint32_t>(reg64(ctx, 2));
                    if (nv == 0)
                    {
                        other = 0;
                        break;
                    }
                    const uint64_t xy = g.ldu64(v);
                    const uint32_t z = g.ld32(v + 8u);
                    g.stu64(nv, xy);
                    g.st32(nv + 8u, z);
                    setReg64(ctx, 4, xy);
                    setReg(ctx, 5, z);
                    g.st32(nv + 0xCu, g.ld32(v + 0xCu));
                    if (prev == 0)
                    {
                        g.st32(copy + 4u, nv);
                        g.st32(nv + 0x10u, nv);
                    }
                    else
                    {
                        g.st32(nv + 0x10u, g.ld32(prev + 0x10u));
                        g.st32(prev + 0x10u, nv);
                    }
                    prev = nv;
                }
            }
            // the plane turned round, on the stack
            g.stu64(flipped, g.ldu64(plane));
            g.stu64(flipped + 8u, g.ldu64(plane + 8u));
            g.stu64(flipped + 0x10u, g.ldu64(plane + 0x10u));
            for (uint32_t k = 0; k < 4; ++k)
            {
                const float f = neg_s(g.ldf(flipped + k * 4u));
                ctx->f[k == 3 ? 0 : k + 1] = f;
                g.stf(flipped + k * 4u, f);
            }
            call(rdram, ctx, runtime, 0x21A468u, {p, plane});       // ClipPolygonBehind
            call(rdram, ctx, runtime, 0x21A468u, {other, flipped}); // ClipPolygonBehind
            push(outA, p);
            push(outB, other);
        }
    }
    ret(ctx, 1u);
}
} // namespace fn_0021a758

// ===== 0x21AA50 Create3_5C02BC (was 0021aa50_Create3_5C02BC.cpp) =====
// 0x21AA50 Create3_5C02BC(): the words at 0x5C02C0, 0x5C02BC and 0x5C02C4 = 0x24C310(0x18, 0x80, 4, 5),
// 0x24C310(0x14, 0x200, 4, 5) and 0x24C310(0x18, 0x80, 4, 5); returns the last.
#include "ps2x_decomp.h"
namespace fn_0021aa50 {
PS2X_DECOMP(0x21AA50, Create3_5C02BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C310u, {0x18u, 0x80u, 4u, 5u});
    g.st32(0x5C02C0u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24C310u, {0x14u, 0x200u, 4u, 5u});
    g.st32(0x5C02BCu, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24C310u, {0x18u, 0x80u, 4u, 5u});
    g.st32(0x5C02C4u, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_0021aa50

// ===== 0x21AAB8 Release3_5C02BC (was 0021aab8_Release3_5C02BC.cpp) =====
// 0x21AAB8 Release3_5C02BC(): 0x24C418 on the words at 0x5C02C0, 0x5C02BC and 0x5C02C4, in that order.
#include "ps2x_decomp.h"
namespace fn_0021aab8 {
PS2X_DECOMP(0x21AAB8, Release3_5C02BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(0x5C02C0u)});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(0x5C02BCu)});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(0x5C02C4u)});
    retVoid(ctx);
}
} // namespace fn_0021aab8

// ===== 0x21AAF8 NegateVec4 (was 0021aaf8_NegateVec4.cpp) =====
// 0x21AAF8 NegateVec4(v): negates the 4 floats at v (f0 = the last one).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0021aaf8 {
PS2X_DECOMP(0x21AAF8, NegateVec4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    float x[4];
    for (uint32_t k = 0; k < 4; ++k)
        x[k] = FPU_NEG_S(g.ldf(v + k * 4u));
    for (uint32_t k = 0; k < 4; ++k)
        g.stf(v + k * 4u, x[k]);
    ctx->f[0] = x[3];
    retVoid(ctx);
}
} // namespace fn_0021aaf8
