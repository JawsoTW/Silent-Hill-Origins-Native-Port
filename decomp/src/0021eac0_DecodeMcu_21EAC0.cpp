// 0x21EAC0 DecodeMcu(cinfo, MCU_data): libjpeg jdhuff.c decode_mcu (baseline Huffman), with process_restart and
// six copies of jpeg_fill_bit_buffer written in line. For every block of the MCU: the DC symbol (lookahead table, or
// jpeg_huff_decode 0x21E6D0) gives a size s, s more bits give the difference (HUFF_EXTEND with extend_test 0x6A6670 /
// extend_offset 0x6A66B0), which is added to last_dc_val of the block's component and stored; then 63 AC
// coefficients by run / size symbols into natural order (0x6A56B8), or, for a component nothing needs, the same
// symbols only skipped. Filling the bit buffer reads bytes through the source (fill_input_buffer when empty), stops
// at a marker (kept in unread_marker), and past the data pads with zeros once with a JWRN_HIT_MARKER warning. The bit
// buffer is shifted arithmetically (dsrav), as the game does. Out of data returns 0 with nothing saved; else the
// source position, bit state and DC values are saved, restarts_to_go goes down and it returns 1.
// a0-t1 are mirrored as the game leaves them, since every call sees them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21EAC0, DecodeMcu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const auto F = [&](uint32_t off) { return frame.at(off); };
    const int saves[10][2] = {{16, 0xE0}, {17, 0xD0}, {18, 0xC0}, {19, 0xB0}, {20, 0xA0},
                              {21, 0x90}, {22, 0x80}, {23, 0x70}, {30, 0x60}, {31, 0x50}};
    for (const auto &sv : saves) // the registers are kept in the frame and come back from it
        std::memcpy(mem(rdram, F(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, F(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    constexpr uint32_t kExtendTest = 0x6A6670u, kExtendOffset = 0x6A66B0u, kNaturalOrder = 0x6A56B8u;

    uint64_t r[6]; // a0-t1 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 6; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 6; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5];
    const auto u = [](uint64_t v) { return static_cast<uint32_t>(v); };
    const auto lt = [](uint64_t a, uint64_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    reload();

    g.st32(F(0x30), cinfo);
    g.st32(F(0x34), arg(ctx, 1));
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    g.st32(F(0x38), entropy);

    // jpeg_fill_bit_buffer as written in line, copy 0-5 (DC symbol, DC bits, AC symbol, AC bits, skipped AC symbol,
    // skipped AC bits): fills the state at sp from get_buffer t1 / bits_left a2. The copies differ only in the
    // registers they leave behind.
    const auto fill = [&](int copy, uint32_t nbits) {
        const uint32_t ci = g.ld32(F(0x14));
        uint64_t buffer = t1;
        uint32_t bits = u(a2);
        uint32_t next = g.ld32(F(0)), left = g.ld32(F(4));
        const auto getByte = [&]() {
            if (left == 0)
            {
                a0 = sext(ci);
                if (callAt(g.ld32(g.ld32(ci + 0x18u) + 0xCu)) == 0) // fill_input_buffer
                    return false;
                const uint32_t src = g.ld32(ci + 0x18u);
                left = g.ld32(src + 4u);
                next = g.ld32(src);
            }
            a2 = g.ld8(next);
            --left;
            ++next;
            return true;
        };
        bool noMore = g.ld32(ci + 0x1A0u) != 0; // unread_marker
        if (!noMore && lt(bits, 25))
            for (;;)
            {
                if (!getByte())
                    return false;
                if (copy == 3)
                    a1 = 0xFF;
                if (copy == 5)
                    a3 = 0xFF;
                if (u(a2) == 0xFF)
                {
                    do
                        if (!getByte())
                            return false;
                    while (u(a2) == 0xFF);
                    if (u(a2) != 0) // a marker: keep it and stop
                    {
                        g.st32(ci + 0x1A0u, u(a2));
                        noMore = true;
                        break;
                    }
                    a2 = 0xFF; // FF 00 is a data FF
                }
                buffer = (buffer << 8) | a2;
                bits += 8;
                if (!lt(bits, 25))
                    break;
            }
        const bool symbol = copy == 0 || copy == 2 || copy == 4;
        if (noMore && (symbol ? lt(bits, 0) : lt(bits, nbits)))
        {
            if (copy == 0 || copy == 2 || copy == 3)
                t0 = 25;
            if (copy >= 4)
                a0 = 25;
            const uint32_t ent = g.ld32(ci + 0x1BCu);
            if (g.ld32(ent + 8u) == 0) // insufficient_data
            {
                const uint32_t err = g.ld32(ci);
                g.st32(err + 0x14u, 0x75u); // JWRN_HIT_MARKER
                if (copy < 2)
                    a2 = sext(err);
                else if (copy < 4)
                    a2 = 0x75;
                else
                    t0 = 0x75;
                a0 = sext(ci);
                a1 = ~0ull;
                callAt(g.ld32(g.ld32(ci) + 4u)); // emit_message(cinfo, -1)
                const uint32_t ent2 = g.ld32(ci + 0x1BCu);
                if (copy < 2)
                    a0 = sext(ent2);
                else if (copy < 4)
                    a3 = 1;
                g.st32(ent2 + 8u, 1u);
                if (copy == 0 || copy == 2 || copy == 3)
                    t0 = 25;
                if (copy >= 4)
                    a0 = 25;
            }
            buffer <<= (25u - bits) & 63u;
            bits = 25;
        }
        g.st32(F(0x10), bits);
        g.st32(F(0), next);
        g.st32(F(4), left);
        g.st64(F(8), buffer);
        return true;
    };
    // one Huffman symbol (HUFF_DECODE) from the table at tblAt (a frame slot) or tbl; copy picks the fill
    const auto decodeSymbol = [&](int copy, uint32_t tbl, bool tblInA3Slot, int32_t &symbol) {
        bool slow = false;
        if (lt(a2, 8))
        {
            if (!fill(copy, 0u))
                return false;
            a2 = sext(g.ld32(F(0x10)));
            t1 = g.ld64(F(8));
            if (lt(a2, 8))
            {
                t0 = 1;
                slow = true;
            }
        }
        if (!slow)
        {
            if (copy == 2)
                a0 = sext(tbl);
            if (copy == 4)
                a1 = sext(tbl);
            const uint32_t look =
                static_cast<uint32_t>(static_cast<int64_t>(t1) >> ((u(a2) - 8u) & 63u)) & 0xFFu;
            t0 = sext(g.ld32(tbl + look * 4u + 0x11Cu)); // look_nbits
            if (u(t0) != 0)
            {
                a2 = sext(u(a2) - u(t0));
                symbol = g.ld8(tbl + look + 0x51Cu); // look_sym
                return true;
            }
            t0 = 9;
        }
        a3 = sext(tbl);
        (void)tblInA3Slot;
        a1 = t1;
        a0 = sext(F(0));
        symbol = static_cast<int32_t>(u(callAt(0x21E6D0u))); // jpeg_huff_decode
        t1 = g.ld64(F(8));
        if (symbol < 0)
            return false;
        a2 = sext(g.ld32(F(0x10)));
        return true;
    };
    // GET_BITS(s) and HUFF_EXTEND, leaving a1 / a3 / t0 as the game does; the value ends in valueReg
    const auto getExtended = [&](int32_t s, uint64_t &valueReg) {
        a3 = sext(static_cast<uint32_t>(s) * 4u);
        a2 = sext(u(a2) - static_cast<uint32_t>(s));
        t0 = sext(kExtendTest);
        a1 = sext(u(a3) + kExtendTest);
        const uint32_t mask = (1u << (static_cast<uint32_t>(s) & 31u)) - 1u;
        a0 = sext(static_cast<uint32_t>(static_cast<int64_t>(t1) >> (u(a2) & 63u))) & sext(mask);
        uint32_t v = u(a0);
        if (static_cast<int32_t>(v) < static_cast<int32_t>(g.ld32(u(a1)))) // extend_test[s]
            v += g.ld32(u(a3) + kExtendOffset);
        valueReg = sext(v);
    };

    if (g.ld32(cinfo + 0x114u) != 0) // restart_interval
    {
        t0 = sext(entropy);
        if (g.ld32(entropy + 0x30u) == 0) // restarts_to_go: process_restart
        {
            a2 = sext(g.ld32(entropy + 0x18u));
            a3 = sext(g.ld32(cinfo + 0x1B8u));
            a1 = lt(~0ull, a2) ? 1 : 0;
            const int32_t bits = static_cast<int32_t>(u(a2));
            g.st32(u(a3) + 0x18u, g.ld32(u(a3) + 0x18u) + static_cast<uint32_t>(bits / 8)); // discarded_bytes
            a1 = sext(entropy);
            g.st32(entropy + 0x18u, 0u);
            a2 = sext(cinfo);
            if (callAt(g.ld32(g.ld32(cinfo + 0x1B8u) + 8u)) == 0) // read_restart_marker
                return finish(0u);
            a3 = sext(cinfo);
            a0 = 0;
            if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) > 0)
            {
                t0 = sext(entropy);
                do
                {
                    g.st32(entropy + 0x20u + u(a0) * 4u, 0u); // last_dc_val
                    a0 = sext(u(a0) + 1u);
                    a1 = sext(cinfo);
                } while (lt(a0, g.ld32(cinfo + 0x148u)));
            }
            a2 = sext(cinfo);
            a3 = sext(entropy);
            g.st32(entropy + 0x30u, g.ld32(cinfo + 0x114u));
            if (g.ld32(cinfo + 0x1A0u) == 0)
                g.st32(entropy + 8u, 0u); // insufficient_data
        }
    }
    t0 = sext(entropy);

    if (g.ld32(entropy + 8u) == 0) // insufficient_data: skip the data
    {
        g.st32(F(0x3C), 0u);
        g.st32(F(0x14), cinfo);
        const uint32_t src = g.ld32(cinfo + 0x18u);
        a0 = sext(src);
        a1 = sext(g.ld32(cinfo + 0x164u)); // blocks_in_MCU
        g.st32(F(0), g.ld32(src));
        g.st32(F(4), g.ld32(src + 4u));
        t1 = g.ld64(entropy + 0x10u); // get_buffer
        a2 = sext(g.ld32(entropy + 0x18u)); // bits_left
        const uint64_t dc0 = g.ldu64(entropy + 0x20u), dc1 = g.ldu64(entropy + 0x28u);
        a0 = dc1;
        g.stu64(F(0x20), dc0); // last_dc_val[], saved state
        g.stu64(F(0x28), dc1);
        if (static_cast<int32_t>(u(a1)) > 0)
        {
            g.st32(F(0x48), 0u);
            for (;;)
            {
                const uint32_t blk4 = g.ld32(F(0x48));
                a1 = sext(entropy);
                a3 = sext(blk4);
                g.st32(F(0x40), g.ld32(g.ld32(F(0x34)) + blk4)); // block
                const uint32_t actbl = g.ld32(entropy + blk4 + 0x7Cu);
                a0 = sext(actbl);
                const uint32_t dctbl = g.ld32(entropy + blk4 + 0x54u);
                g.st32(F(0x44), actbl);

                // the DC difference
                int32_t s;
                if (!decodeSymbol(0, dctbl, false, s))
                    return finish(0u);
                uint64_t diff = sext(static_cast<uint32_t>(s));
                if (s != 0)
                {
                    if (lt(a2, static_cast<uint32_t>(s)))
                    {
                        if (!fill(1, static_cast<uint32_t>(s)))
                            return finish(0u);
                        t1 = g.ld64(F(8));
                        a2 = sext(g.ld32(F(0x10)));
                    }
                    getExtended(s, diff);
                }
                a0 = sext(entropy);
                a1 = sext(g.ld32(F(0x48)));
                a3 = sext(cinfo);
                if (g.ld32(entropy + u(a1) + 0xA4u) != 0) // dc_needed
                {
                    const uint32_t at = F(0x20) + g.ld32(cinfo + u(a1) + 0x168u) * 4u; // MCU_membership
                    const uint32_t dc = u(diff) + g.ld32(at);
                    a0 = sext(at);
                    g.st32(at, dc);
                    t0 = sext(g.ld32(F(0x40)));
                    g.st16(u(t0), static_cast<uint16_t>(dc));
                }
                a0 = sext(g.ld32(F(0x48)));
                const bool acNeeded = g.ld32(entropy + u(a0) + 0xCCu) != 0;

                // the AC coefficients
                for (uint32_t k = 1;;)
                {
                    if (!decodeSymbol(acNeeded ? 2 : 4, g.ld32(F(0x44)), true, s))
                        return finish(0u);
                    const int32_t run = s >> 4;
                    s &= 15;
                    a0 = sext(static_cast<uint32_t>(run));
                    if (s != 0)
                    {
                        k += static_cast<uint32_t>(run);
                        if (acNeeded)
                        {
                            if (lt(a2, static_cast<uint32_t>(s)))
                            {
                                if (!fill(3, static_cast<uint32_t>(s)))
                                    return finish(0u);
                                t1 = g.ld64(F(8));
                                a2 = sext(g.ld32(F(0x10)));
                            }
                            getExtended(s, a1);
                            a0 = sext(kNaturalOrder);
                            a3 = sext(g.ld32(F(0x40)));
                            g.st16(u(a3) + g.ld32(kNaturalOrder + k * 4u) * 2u, static_cast<uint16_t>(u(a1)));
                        }
                        else
                        {
                            if (lt(a2, static_cast<uint32_t>(s)))
                            {
                                if (!fill(5, static_cast<uint32_t>(s)))
                                    return finish(0u);
                                t1 = g.ld64(F(8));
                                a2 = sext(g.ld32(F(0x10)));
                            }
                            a2 = sext(u(a2) - static_cast<uint32_t>(s)); // DROP_BITS
                        }
                    }
                    else
                    {
                        a1 = sext(cinfo);
                        if (run != 15) // end of block
                            break;
                        k += 15;
                    }
                    if (++k >= 64)
                        break;
                }

                a1 = sext(cinfo);
                const uint32_t blkn = g.ld32(F(0x3C)) + 1u;
                a3 = sext(blkn);
                t0 = sext(g.ld32(F(0x48)) + 4u);
                g.st32(F(0x3C), blkn);
                g.st32(F(0x48), u(t0));
                if (!lt(blkn, g.ld32(cinfo + 0x164u)))
                    break;
            }
        }
        // save the source position, bit state and DC values
        const uint32_t src2 = g.ld32(cinfo + 0x18u);
        g.st32(src2, g.ld32(F(0)));
        g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(F(4)));
        g.st64(entropy + 0x10u, t1);
        g.st32(entropy + 0x18u, u(a2));
        g.stu64(entropy + 0x20u, g.ldu64(F(0x20)));
        g.stu64(entropy + 0x28u, g.ldu64(F(0x28)));
    }
    g.st32(entropy + 0x30u, g.ld32(entropy + 0x30u) - 1u); // restarts_to_go
    finish(1u);
}
