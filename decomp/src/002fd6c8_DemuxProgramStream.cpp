// 0x2FD6C8 DemuxProgramStream (owner, data, length, ring, ringSize): splits length bytes of an MPEG program stream at data (inside the ring
// buffer ring .. ring+ringSize) into packets. A bit reader on the stack looks 64 bits ahead; pack headers (0x1BA) go to 0x2FB278,
// each packet to 0x2FB920 (PES header), then to the handler of the first entry of the stream table ([owner+0x40] +0x60, count
// +0x64; 32-byte entries: id, mask, handler, argument, gp) whose masked id matches, or the default handler (id 0xBDFF000000).
// A handler gets (owner, packet, argument) with its own gp; packet = kind 6, payload start and end in the ring, and the header
// words. Stops at an end code (0x1B9), at the end of the data, or when a handler returns 0; returns the byte position after the
// last packet handed on
#include "decomp_d.h"

PS2X_DECOMP(0x2FD6C8, DemuxProgramStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x150);
    const uint32_t sp = frame.at(0);
    const uint32_t owner = arg(ctx, 0), data = arg(ctx, 1), length = arg(ctx, 2), ring = arg(ctx, 3), ringSize = arg(ctx, 4);
    const uint32_t reader = sp;        // +0 look-ahead (64 bits), +8 bit position, +0x10 base, +0x14 next byte, +0x18 bits held,
                                       // +0x1C ring start, +0x20 ring end, +0x24 ring size
    const uint32_t header = sp + 0x30; // what the pack / PES header readers fill in (+0x18 stream id)
    const uint32_t packet = sp + 0x80; // what a handler gets
    const uint32_t dec = g.ld32(owner + 0x40);
    const uint32_t table = g.ld32(dec + 0x60);
    const int32_t endBits = static_cast<int32_t>(length << 3);

    // fill the reader's look-ahead with the first 8 bytes
    uint64_t bits = 0;
    uint32_t next = data;
    int32_t held = 0;
    do
    {
        bits |= static_cast<uint64_t>(g.ld8(next)) << (56 - held);
        if (++next >= ring + ringSize)
            next = ring;
        held += 8;
    } while (held <= 56);
    g.st64(reader, bits);
    g.st64(reader + 8, 0);
    g.st32(reader + 0x10, data);
    g.st32(reader + 0x14, next);
    g.st32(reader + 0x18, held);
    g.st32(reader + 0x1C, ring);
    g.st32(reader + 0x20, ring + ringSize);
    g.st32(reader + 0x24, ringSize);

    // the default handler
    uint32_t defaultFn = 0, defaultArg = 0, defaultGp = 0;
    const int32_t entries = static_cast<int32_t>(g.ld32(dec + 0x64));
    for (int32_t i = 0; i < entries; ++i)
    {
        const uint32_t e = table + i * 32;
        if (g.ld64(e) == 0xBDFF000000ull)
        {
            defaultGp = g.ld32(e + 0x18);
            defaultFn = g.ld32(e + 0x10);
            defaultArg = g.ld32(e + 0x14);
        }
        if (defaultFn != 0)
            break;
    }

    auto code = [&] { return static_cast<int32_t>(g.ld64(reader) >> 32); }; // start code in the look-ahead
    auto atStartCode = [&] { return (g.ld64(reader) >> 40) == 1; };
    auto position = [&] { return static_cast<int32_t>(g.ld32(reader + 8)); };
    // a payload pointer: the base plus a header's bit offset, wrapped in the ring
    auto payload = [&](uint32_t bitOffset) {
        uint32_t p = g.ld32(reader + 0x10) + static_cast<uint32_t>(static_cast<int32_t>(g.ld32(bitOffset)) >> 3);
        if (!(p < g.ld32(reader + 0x20)))
            p -= g.ld32(reader + 0x24);
        return p;
    };
    auto deliver = [&](uint32_t fn, uint32_t fnArg, uint32_t fnGp) {
        g.st32(packet, 6);
        g.st32(packet + 4, payload(header + 0x40));
        g.st32(packet + 8, payload(header + 0x38));
        g.st64(packet + 0x10, g.ld64(header + 0x28));
        g.st32(packet + 0xC, g.ld32(header + 0x3C));
        g.st64(packet + 0x18, g.ld64(header + 0x30));
        const uint64_t ownGp = reg64(ctx, 28);
        setReg(ctx, 28, fnGp);
        const uint32_t r = jal(rdram, ctx, runtime, fn, {owner, packet, fnArg});
        setReg64(ctx, 28, ownGp);
        return r;
    };

    uint32_t keepGoing = 1;
    int32_t result = 0;
    for (;;)
    {
        if (code() == 0x1BA)
            jal(rdram, ctx, runtime, 0x2FB278u, {reader, header}); // pack header
        while (atStartCode() && code() != 0x1BA && code() != 0x1B9 && position() < endBits && keepGoing != 0)
        {
            jal(rdram, ctx, runtime, 0x2FB920u, {dec, reader, header + 0x18}); // PES packet header
            if (endBits < position())
                continue;
            int32_t n = static_cast<int32_t>(g.ld32(dec + 0x64));
            const uint64_t id = g.ld64(header + 0x18);
            int32_t i = 0;
            for (; i < n; ++i)
            {
                const uint32_t e = table + i * 32;
                setReg(ctx, 7, e); // a3 (the handler sees it)
                if ((id & g.ld64(e + 8)) == g.ld64(e))
                {
                    keepGoing = deliver(g.ld32(e + 0x10), g.ld32(e + 0x14), g.ld32(e + 0x18));
                    n = static_cast<int32_t>(g.ld32(dec + 0x64));
                    break;
                }
            }
            if (i == n && defaultFn != 0)
                keepGoing = deliver(defaultFn, defaultArg, defaultGp);
            if (keepGoing != 0)
                result = static_cast<int32_t>(static_cast<uint32_t>(g.ld64(reader + 8) >> 3));
        }
        if (endBits < position() || code() != 0x1BA)
            break;
    }
    ret(ctx, static_cast<uint32_t>(result));
}
