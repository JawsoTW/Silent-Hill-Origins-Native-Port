// 0x2FB278 ReadPackHeader (bits, out): reads an MPEG-2 pack header from the bit reader (+0 a 64-bit cache, top bit first; +8 the bit
// position; +0x14 the next byte, +0x18 the bits in the cache, refilled to at least 57 from the ring +0x1C..+0x20): the start code and
// '01', the 33-bit SCR (bit 32 to out +8, the low 32 bits to out +4, its extension to out +0), the mux rate and markers, and the
// stuffing bytes; out +0xC = 1 and the system header read by 0x2FB0A8 when the next 32 bits are 0x000001BB (else 0); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2FB278, ReadPackHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t bits = arg(ctx, 0), out = arg(ctx, 1);
    // drop n bits from the cache, refill it a byte at a time, count them
    const auto skip = [&](uint32_t n) {
        g.stu64(bits, g.ldu64(bits) << n);
        g.st32(bits + 0x18, g.ld32(bits + 0x18) - n);
        if (static_cast<int32_t>(g.ld32(bits + 0x18)) < 57)
        {
            const uint32_t end = g.ld32(bits + 0x20);
            do
            {
                const uint32_t at = g.ld32(bits + 0x14);
                const int32_t have = static_cast<int32_t>(g.ld32(bits + 0x18));
                const uint64_t byte = g.ld8(at);
                g.stu64(bits, g.ldu64(bits) | byte << ((56 - have) & 63));
                g.st32(bits + 0x14, at + 1 < end ? at + 1 : g.ld32(bits + 0x1C));
                g.st32(bits + 0x18, static_cast<uint32_t>(have + 8));
            } while (static_cast<int32_t>(g.ld32(bits + 0x18)) < 57);
        }
        g.stu64(bits + 8, g.ldu64(bits + 8) + n);
    };
    const auto read = [&](uint32_t n) {
        const uint32_t v = static_cast<uint32_t>(g.ldu64(bits) >> (64 - n));
        skip(n);
        return v;
    };
    skip(34); // pack start code and '01'
    const uint32_t scrHigh = read(3);
    skip(1);
    const uint32_t scrMid = read(15);
    skip(1);
    const uint32_t scrLow = read(15);
    skip(1);
    g.st32(out, read(9)); // SCR extension
    skip(30); // marker, mux rate, markers, reserved
    const uint32_t stuffing = read(3);
    g.st32(out + 4, scrHigh << 30 | scrMid << 15 | scrLow);
    g.st32(out + 8, scrHigh >> 2);
    for (uint32_t i = 0; i < stuffing; i++)
        skip(8);
    if (static_cast<int32_t>(g.ld32(bits + 4)) == 0x1BB)
    {
        g.st32(out + 0xC, 1);
        jal(rdram, ctx, runtime, 0x2FB0A8u, {bits, out});
    }
    else
        g.st32(out + 0xC, 0);
    ret(ctx, 1);
}
