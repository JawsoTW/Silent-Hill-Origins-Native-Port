// 0x21E6D0 HuffDecode(state, get_buffer, bits_left, htbl, min_bits): libjpeg jdhuff jpeg_huff_decode, the slow
// Huffman decode, with jpeg_fill_bit_buffer inline twice. Makes sure min_bits are in the buffer, reads a code of that
// length and adds one bit at a time while it is above maxcode[l] (64-bit longs in this build); past 16 bits it warns
// JWRN_HUFF_BAD_CODE and returns 0, else it returns huffval[code + valoffset[l]]. Refilling reads bytes from the
// source (fill_input_buffer when empty) up to 25 bits, unstuffs FF 00, stops at a marker (saved as unread_marker);
// with no more data it warns JWRN_HIT_MARKER once and pads with zeros. A failed fill_input_buffer returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21E6D0, HuffDecode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0), htbl = arg(ctx, 3);
    uint64_t buffer = reg64(ctx, 5);
    uint32_t bits = arg(ctx, 2);
    uint32_t l = static_cast<uint32_t>(reg64(ctx, 8)); // min_bits (t0), then the code length
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{30, 0x20}, {20, 0x60}, {16, 0xA0}, {17, 0x90}, {18, 0x80},
                             {19, 0x70}, {21, 0x50}, {22, 0x40}, {23, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(frame.at(0), htbl);
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };

    // jpeg_fill_bit_buffer(state, buffer, bits, nbits): 1 = done (state updated), 0 = fill_input_buffer failed.
    // a2 carries the bytes read, as in the game, since the source's fill_input_buffer sees it.
    const auto fill = [&](uint32_t nbits) {
        const uint32_t cinfo = g.ld32(state + 0x14u);
        uint32_t next = g.ld32(state), left = g.ld32(state + 4u);
        uint64_t buf = buffer;
        uint32_t nb = bits;
        const auto readByte = [&](uint32_t &c) {
            if (left == 0)
            {
                setReg(ctx, 4, cinfo);
                call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x18u) + 0xCu), {}); // fill_input_buffer
                if (reg64(ctx, 2) == 0)
                    return false;
                const uint32_t src = g.ld32(cinfo + 0x18u);
                left = g.ld32(src + 4u);
                next = g.ld32(src);
            }
            c = g.ld8(next);
            setReg(ctx, 6, c);
            --left;
            ++next;
            return true;
        };
        bool marker = g.ld32(cinfo + 0x1A0u) != 0;
        if (!marker)
        {
            while (lt(nb, 25u))
            {
                uint32_t c;
                if (!readByte(c))
                    return false;
                if (c == 0xFFu)
                {
                    do
                    {
                        if (!readByte(c))
                            return false;
                    } while (c == 0xFFu);
                    if (c != 0)
                    {
                        g.st32(cinfo + 0x1A0u, c); // a marker: stop here
                        marker = true;
                        break;
                    }
                    c = 0xFFu;
                    setReg(ctx, 6, c);
                }
                buf = (buf << 8) | c;
                nb += 8u;
            }
        }
        if (marker && lt(nb, nbits))
        {
            const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
            if (g.ld32(entropy + 8u) == 0)
            {
                const uint32_t err = g.ld32(cinfo);
                g.st32(err + 0x14u, 0x75u); // WARNMS(cinfo, JWRN_HIT_MARKER)
                setReg(ctx, 4, cinfo);
                setReg(ctx, 5, 0xFFFFFFFFu);
                setReg(ctx, 6, err);
                call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // emit_message
                g.st32(g.ld32(cinfo + 0x1BCu) + 8u, 1u); // insufficient_data
            }
            buf <<= ((25u - nb) & 63u);
            nb = 25u;
        }
        g.st32(state, next);
        g.st32(state + 4u, left);
        g.st64(state + 8u, buf);
        g.st32(state + 0x10u, nb);
        return true;
    };
    const auto bitsOf = [&](uint32_t shift) {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(
            static_cast<uint32_t>(static_cast<int64_t>(buffer) >> (shift & 63u)))));
    };
    const auto failed = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
        ret(ctx, 0xFFFFFFFFu);
    };

    if (lt(bits, l)) // CHECK_BIT_BUFFER(min_bits)
    {
        if (!fill(l))
            return failed();
        buffer = g.ld64(state + 8u);
        setReg64(ctx, 5, buffer);
        bits = g.ld32(state + 0x10u);
    }
    bits -= l;
    setReg(ctx, 6, bits);
    setReg(ctx, 8, htbl);
    uint32_t maxAt = htbl + l * 8u;
    setReg(ctx, 7, maxAt);
    uint64_t code = bitsOf(bits) & static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((1u << (l & 31u)) - 1u)));
    if (static_cast<int64_t>(g.ld64(maxAt)) < static_cast<int64_t>(code))
        g.st32(frame.at(4), maxAt);
    while (static_cast<int64_t>(g.ld64(maxAt)) < static_cast<int64_t>(code))
    {
        code <<= 1;
        if (!lt(0u, bits)) // CHECK_BIT_BUFFER(1)
        {
            if (!fill(1u))
                return failed();
            buffer = g.ld64(state + 8u);
            setReg64(ctx, 5, buffer);
            bits = g.ld32(state + 0x10u);
        }
        --bits;
        setReg(ctx, 6, bits);
        maxAt = g.ld32(frame.at(4)) + 8u;
        g.st32(frame.at(4), maxAt);
        code |= bitsOf(bits) & 1u;
        ++l;
    }
    g.st64(state + 8u, buffer);
    g.st32(state + 0x10u, bits);
    uint32_t result = 0;
    if (lt(l, 17u))
    {
        const uint64_t at = code + g.ld64(htbl + l * 8u + 0x90u); // valoffset[l]
        result = g.ld8(g.ld32(htbl + 0x118u) + static_cast<uint32_t>(at) + 0x11u); // huffval
    }
    else
    {
        const uint32_t cinfo = g.ld32(state + 0x14u);
        g.st32(g.ld32(cinfo) + 0x14u, 0x76u); // WARNMS(cinfo, JWRN_HUFF_BAD_CODE)
        setReg(ctx, 4, g.ld32(state + 0x14u));
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, g.ld32(g.ld32(g.ld32(state + 0x14u)) + 4u), {});
    }
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    ret(ctx, result);
}
