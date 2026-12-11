// 0x208BB0 GetDht(cinfo): libjpeg jdmarker get_dht. Reads the marker length, then while more than 16 bytes are
// left: the table index (traced, JTRC_DHT), the 16 code counts (traced twice, JTRC_HUFFBITS) and the values; more
// than 256 values or more than the length is JERR_BAD_HUFF_TABLE. Index bit 0x10 picks the AC tables (cinfo +0xC4)
// over the DC ones (+0xB4); an index of 4 or more is JERR_DHT_INDEX. A missing table is made (0x21C038,
// jpeg_alloc_huff_table), then the 17 count bytes and all 256 value bytes (unread ones included) are copied in.
// A length left over is JERR_BAD_LENGTH. Over 256 values still all get read, past the 256-byte buffer into the
// saved registers, since error_exit is expected not to return. Saves the source position back; returns 1, or 0 when the source ran dry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x208BB0, GetDht, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x1C0);
    const int saves[9][2] = {{17, 0x1A0}, {16, 0x1B0}, {18, 0x190}, {19, 0x180}, {20, 0x170},
                             {22, 0x150}, {23, 0x140}, {30, 0x130}, {21, 0x160}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x120), reg64(ctx, 31));
    // the saved registers come back from the frame, which a table of more than 256 values overruns (as in the game)
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x120)));
        ret(ctx, v0);
    };

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t left = g.ld32(src + 4u), next = g.ld32(src);
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {}); // fill_input_buffer
            if (reg64(ctx, 2) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        out = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto errorExit = [&](uint32_t code) {
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };
    const auto emit = [&]() {
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message
    };

    uint32_t b;
    if (!inputByte(b))
        return finish(0u);
    int64_t length = static_cast<int32_t>(b << 8);
    if (!inputByte(b))
        return finish(0u);
    length += b;
    length -= 2;

    const uint32_t bits = frame.at(0), huffval = frame.at(0x20);
    while (length >= 17)
    {
        uint32_t index;
        if (!inputByte(index))
            return finish(0u);
        g.st32(err() + 0x14u, 0x50u); // TRACEMS1(cinfo, 1, JTRC_DHT, index)
        g.st32(err() + 0x18u, index);
        setReg(ctx, 5, 1u);
        emit();

        g.st8(bits, 0u);
        int32_t count = 0;
        for (uint32_t i = 1; i < 17u; ++i)
        {
            if (!inputByte(b))
                return finish(0u);
            g.st8(bits + i, static_cast<uint8_t>(b));
            count += static_cast<int32_t>(b);
        }
        length -= 17;

        for (uint32_t half = 0; half < 2; ++half) // TRACEMS8(cinfo, 2, JTRC_HUFFBITS, bits[1..8]) then bits[9..16]
        {
            const uint32_t e = err();
            for (uint32_t k = 0; k < 8u; ++k)
                g.st32(e + 0x18u + 4u * k, g.ld8(bits + 1u + 8u * half + k));
            g.st32(err() + 0x14u, 0x56u);
            setReg(ctx, 5, 2u);
            setReg(ctx, 6, half ? 0x56u : e + 0x18u);
            setReg(ctx, 7, half ? e : g.ld8(bits + 1u));
            emit();
        }

        if (count > 256 || length < count)
            errorExit(8u); // JERR_BAD_HUFF_TABLE
        for (int32_t i = 0; i < count; ++i)
        {
            if (!inputByte(b))
                return finish(0u);
            g.st8(huffval + static_cast<uint32_t>(i), static_cast<uint8_t>(b));
        }
        length -= count;

        uint32_t slot;
        if (index & 0x10u)
        {
            index -= 0x10u;
            slot = cinfo + 0xC4u + index * 4u; // ac_huff_tbl_ptrs
        }
        else
            slot = cinfo + 0xB4u + index * 4u; // dc_huff_tbl_ptrs
        if (index >= 4u)
        {
            g.st32(err() + 0x14u, 0x1Eu); // JERR_DHT_INDEX
            g.st32(err() + 0x18u, index);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, err());
            call(rdram, ctx, runtime, g.ld32(err()), {});
        }
        if (g.ld32(slot) == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, 0x21C038u, {}); // jpeg_alloc_huff_table
            g.st32(slot, static_cast<uint32_t>(reg64(ctx, 2)));
        }
        const uint32_t table = g.ld32(slot);
        for (uint32_t k = 0; k < 17u; ++k) // bits
            g.st8(table + k, g.ld8(bits + k));
        for (uint32_t k = 0; k < 256u; ++k) // huffval, all of it
            g.st8(table + 0x11u + k, g.ld8(huffval + k));
        // the copy loop leaves the last 32 bytes in a2 / a3 / t0 / t1
        setReg(ctx, 4, frame.at(0x120));
        setReg(ctx, 5, length < 17 ? 1u : 0u);
        for (uint32_t r = 0; r < 4u; ++r)
            setReg64(ctx, static_cast<int>(6u + r), g.ldu64(huffval + 0xE0u + 8u * r));
    }
    if (length != 0)
        errorExit(0xBu); // JERR_BAD_LENGTH
    g.st32(src + 4u, left);
    g.st32(src, next);
    finish(1u);
}
