// 0x2FB920 ReadPesHeader_2FB920(owner, bits, packet): reads one MPEG program stream packet header from the bit
// reader bits (+0 the next 64 bits, top first; +8 the 64-bit bit position; +0x10 the ring's base; +0x14 the byte
// pointer; +0x18 the bits held; +0x1C / +0x20 where the pointer wraps from / at; +0x24 the ring size). The reader
// tops itself up a byte at a time whenever it holds 56 bits or fewer. packet gets: +0x28 the bit position at the
// start (low word), +0 the stream id (in the high word), +8 the packet length, +0x10 / +0x18 PTS / DTS (-1 when
// absent). For 0xBC, 0xBF (its first 32 bits or'd into +0), 0xF0-0xF2, 0xF8, 0xFF and 0xBE the rest of the packet
// is skipped. Any other id has an MPEG-2 PES header: +0xC the scrambling control, PTS / DTS (33 bits, markers
// skipped), ESCR skipped, the ES rate / trick mode / copy info / CRC fields skipped by the bit counts in the table
// at 0x6B0740 (copied to the stack), and the extension (private data, sequence counter, P-STD buffer and extension
// 2 skipped). With the pack header field flag set the game prints the message at 0x6B0750 (SendOrHandle_2FDD70,
// the reader's registers as the game leaves them) and returns 0. Else the reader jumps to the end of the header:
// +0x20 the bit position there (low word), +0x24 the payload length (length - header length - 3); for 0xBD the sub
// stream's first 32 bits are or'd into +0. Then the payload is skipped (a jump drops the held bits, moves the
// pointer, wrapping by the ring size, and tops up). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2FB920, ReadPesHeader_2FB920, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), bits = arg(ctx, 1), packet = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    auto at = [&](uint32_t off) { return frame.at(off); };
    // the registers a top-up leaves: t0 the bits held before its last byte, t1 the wrap point, t2 the position
    uint64_t lastHeld = 0, wrapAt = 0, posBefore = 0;
    bool toppedUp = false;
    auto topUp = [&]() {
        const uint32_t end = g.ld32(bits + 0x20);
        while (static_cast<int32_t>(g.ld32(bits + 0x18)) < 57)
        {
            const uint32_t p = g.ld32(bits + 0x14);
            const int32_t held = static_cast<int32_t>(g.ld32(bits + 0x18));
            g.st64(bits, g.ld64(bits) | static_cast<uint64_t>(g.ld8(p)) << ((56 - held) & 63));
            g.st32(bits + 0x14, p + 1 < end ? p + 1 : g.ld32(bits + 0x1C));
            g.st32(bits + 0x18, static_cast<uint32_t>(held + 8));
            lastHeld = static_cast<uint64_t>(static_cast<int64_t>(held));
            wrapAt = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(end)));
            toppedUp = true;
        }
    };
    // skip n bits (n below 64) / take the top n bits (1..48)
    auto skip = [&](uint32_t n) {
        g.st64(bits, g.ld64(bits) << (n & 63));
        g.st32(bits + 0x18, g.ld32(bits + 0x18) - n);
        posBefore = g.ld64(bits + 8);
        topUp();
        g.st64(bits + 8, posBefore + n);
    };
    auto take = [&](uint32_t n) {
        const uint64_t v = g.ld64(bits) >> (64 - n);
        skip(n);
        return v;
    };
    // jump forward n bytes: drop what is held, move the pointer (wrapping by the ring size), top up
    auto jumpBytes = [&](uint32_t n) {
        const uint64_t pos = g.ld64(bits + 8) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(n << 3)));
        g.st64(bits, 0);
        uint32_t p = g.ld32(bits + 0x10) + static_cast<uint32_t>(pos >> 3);
        g.st32(bits + 0x18, 0);
        g.st64(bits + 8, pos);
        if (p >= g.ld32(bits + 0x20))
            p -= g.ld32(bits + 0x24);
        g.st32(bits + 0x14, p);
        topUp();
    };
    g.st32(packet + 0x28, g.ld32(bits + 8));
    g.stu64(at(0), g.ldu64(0x6B0740u));
    g.stu64(at(8), g.ldu64(0x6B0748u));
    skip(24); // the start code prefix
    const uint64_t id = take(8) << 32;
    g.st64(packet, id);
    g.st32(packet + 8, static_cast<uint32_t>(take(16)));
    g.st64(packet + 0x10, ~0ull);
    g.st64(packet + 0x18, ~0ull);
    auto isId = [&](uint32_t code) { return id == static_cast<uint64_t>(code) << 32; };
    if (isId(0xBC) || isId(0xBF) || isId(0xF0) || isId(0xF1) || isId(0xFF) || isId(0xF2) || isId(0xF8))
    {
        uint32_t rest = g.ld32(packet + 8);
        if (isId(0xBF))
        {
            g.st64(packet, g.ld64(packet) | static_cast<uint32_t>(take(32)));
            rest -= 4;
        }
        if (rest != 0)
            jumpBytes(rest);
        ret(ctx, 1);
        return;
    }
    if (isId(0xBE)) // padding
    {
        if (g.ld32(packet + 8) != 0)
            jumpBytes(g.ld32(packet + 8));
        ret(ctx, 1);
        return;
    }
    // the PES header
    skip(2); // '10'
    g.st32(packet + 0xC, static_cast<uint32_t>(take(2)));
    skip(4); // priority, alignment, copyright, original
    const uint32_t ptsDts = static_cast<uint32_t>(take(2));
    const uint32_t escr = static_cast<uint32_t>(take(1));
    const uint32_t smallFields = static_cast<uint32_t>(take(4)); // ES rate, trick mode, copy info, CRC
    const uint32_t extension = static_cast<uint32_t>(take(1));
    const uint32_t headerLength = static_cast<uint32_t>(take(8));
    const int64_t headerStart = static_cast<int32_t>(static_cast<uint32_t>(g.ld64(bits + 8)));
    auto timeStamp = [&]() {
        skip(4);
        const uint32_t top = static_cast<uint32_t>(take(3));
        skip(1);
        const uint32_t mid = static_cast<uint32_t>(take(15));
        skip(1);
        const uint32_t low = static_cast<uint32_t>(take(15));
        skip(1);
        return static_cast<uint64_t>(top >> 2) << 32 | ((top << 30) | (mid << 15) | low);
    };
    if (ptsDts & 2)
        g.st64(packet + 0x10, timeStamp());
    if (ptsDts == 3)
        g.st64(packet + 0x18, timeStamp());
    if (escr == 1)
        skip(48);
    if (smallFields != 0)
        skip(g.ld8(at(smallFields)));
    if (extension == 1)
    {
        const uint32_t privateData = static_cast<uint32_t>(take(1));
        const uint32_t packHeader = static_cast<uint32_t>(take(1));
        const uint32_t sequenceCounter = static_cast<uint32_t>(take(1));
        const uint32_t pstdBuffer = static_cast<uint32_t>(take(1));
        skip(3);
        const uint32_t extension2 = static_cast<uint32_t>(take(1));
        if (privateData == 1)
        {
            skip(48);
            skip(48);
            skip(32);
        }
        if (packHeader == 1)
        {
            setReg64(ctx, 7, reg64(ctx, 5));
            setReg64(ctx, 8, lastHeld);
            setReg64(ctx, 9, toppedUp ? wrapAt : id);
            setReg64(ctx, 10, posBefore);
            setReg64(ctx, 11, privateData);
            call(rdram, ctx, runtime, 0x2FDD70u, {owner, 0x6B0750u}); // "pack_header_field_flag needs to be '0' in PS"
            ret(ctx, 0);
            return;
        }
        if (sequenceCounter == 1)
            skip(16);
        if (pstdBuffer == 1)
            skip(16);
        if (extension2 == 1)
        {
            skip(1);
            const uint32_t length = static_cast<uint32_t>(take(7));
            for (uint32_t i = 0; i < length; ++i)
                skip(8);
        }
    }
    // on to the end of the header
    const uint64_t read = g.ld64(bits + 8) - static_cast<uint64_t>(headerStart);
    const uint32_t left = headerLength - static_cast<uint32_t>(read >> 3);
    if (left != 0)
        jumpBytes(left);
    const uint32_t payload = g.ld32(packet + 8) - headerLength;
    uint32_t rest = payload - 3;
    g.st32(packet + 0x24, rest);
    g.st32(packet + 0x20, g.ld32(bits + 8));
    if (isId(0xBD)) // private stream 1: its sub stream id
    {
        g.st64(packet, g.ld64(packet) | static_cast<uint32_t>(take(32)));
        rest = payload - 7;
    }
    if (rest != 0)
        jumpBytes(rest);
    ret(ctx, 1);
}
