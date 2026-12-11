// 0x21F860 FillBitBuffer(state, buffer, bitsLeft, nbits): libjpeg jdhuff jpeg_fill_bit_buffer. The bit reader
// state {+0 next byte, +4 bytes left, +8 64-bit buffer, +0x10 bits left, +0x14 cinfo} takes bytes from the input
// (refilling through the source manager, cinfo +0x18's +0xC; a suspend returns 0) until it holds 25 bits; an 0xFF
// 0x00 pair is a stuffed 0xFF, an 0xFF and anything else a marker (saved at cinfo +0x1A0), after which, as when a
// marker was already pending, missing bits are made up with zeros (warning 0x75 once, entropy +0x1BC's +8 set).
// Writes the state back and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21F860, FillBitBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    uint64_t buffer = reg64(ctx, 5);
    int32_t bits = static_cast<int32_t>(arg(ctx, 2));
    const int32_t nbits = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{19, 0x60}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {16, 0x90}, {17, 0x80}, {20, 0x50}, {30, 0x10}, {18, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t cinfo = g.ld32(state + 0x14u);
    uint32_t next = g.ld32(state), left = g.ld32(state + 4u);
    const auto readByte = [&](uint32_t &value) {
        if (left == 0)
        {
            const uint32_t src = g.ld32(cinfo + 0x18u);
            const uint32_t fn = g.ld32(src + 0xCu);
            setReg(ctx, 3, src);
            if (call(rdram, ctx, runtime, fn, {cinfo}) == 0)
                return false;
            const uint32_t src2 = g.ld32(cinfo + 0x18u);
            left = g.ld32(src2 + 4u);
            next = g.ld32(src2);
        }
        value = g.ld8(next);
        --left;
        ++next;
        return true;
    };

    bool marker = g.ld32(cinfo + 0x1A0u) != 0;
    if (!marker)
    {
        while (bits < 25)
        {
            uint32_t c = 0;
            if (!readByte(c))
                return ret(ctx, 0u);
            if (c == 0xFFu)
            {
                do
                {
                    if (!readByte(c))
                        return ret(ctx, 0u);
                } while (c == 0xFFu);
                if (c != 0)
                {
                    g.st32(cinfo + 0x1A0u, c); // unread_marker
                    marker = true;
                    break;
                }
                c = 0xFFu;
            }
            buffer = (buffer << 8) | c;
            bits += 8;
        }
    }
    if (marker && bits < nbits) // no more bytes: zeros for the missing bits
    {
        if (g.ld32(g.ld32(cinfo + 0x1BCu) + 8u) == 0)
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x75u); // JWRN_HIT_MARKER
            const uint32_t e = g.ld32(cinfo);
            const uint32_t fn = g.ld32(e + 4u);
            setReg(ctx, 2, e);
            setReg(ctx, 3, fn);
            setReg(ctx, 6, err);
            call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
            g.st32(g.ld32(cinfo + 0x1BCu) + 8u, 1u);
        }
        buffer <<= static_cast<uint32_t>(25 - bits) & 63u;
        bits = 25;
    }
    g.st32(state + 0x10u, static_cast<uint32_t>(bits));
    g.st32(state, next);
    g.st32(state + 4u, left);
    g.st64(state + 8u, buffer);
    ret(ctx, 1u);
}
