// 0x20C518 DecodeMcuAcRefine(cinfo, MCU_data): libjpeg jdphuff decode_mcu_AC_refine, with process_restart inline.
// Successive-approximation refinement of AC coefficients Ss..Se (zig-zag order from jpeg_natural_order at
// 0x6A56B8) of the one block: each Huffman symbol (lookahead table, or jpeg_huff_decode 0x21E6D0) gives a run r and
// a size s (anything but 0 / 1 warns JWRN_HUFF_BAD_CODE); a new coefficient gets +/-(1 << Al) by its sign bit, and
// every coefficient already non-zero that is passed gets a correction bit. A symbol with s = 0 and r < 15 starts an
// end-of-band run of 2^r plus r more bits; while one is running the band only gets correction bits. Bits come
// through jpeg_fill_bit_buffer (0x21F860); the bit buffer is shifted arithmetically (dsrav), as the game does.
// Running out of data undoes the new coefficients and returns 0; else the bit state and run are saved, the
// restart count goes down and it returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20C518, DecodeMcuAcRefine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0x1E0);
    const int saves[9][2] = {{16, 0x1D0}, {23, 0x160}, {17, 0x1C0}, {18, 0x1B0}, {19, 0x1A0},
                             {20, 0x190}, {21, 0x180}, {22, 0x170}, {30, 0x150}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x140), reg64(ctx, 31));

    constexpr uint32_t kNaturalOrder = 0x6A56B8u;
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    // locals in the frame: the bit-reader state {next, left, get_buffer, bits_left, cinfo} at 0, newnz_pos at
    // 0x20, then Se, p1, m1, EOBRUN, block, tbl, num_newnz
    const uint32_t state = frame.at(0), newnz = frame.at(0x20), seAt = frame.at(0x120), p1At = frame.at(0x124);
    const uint32_t m1At = frame.at(0x128), eobAt = frame.at(0x12C), blockAt = frame.at(0x130);
    const uint32_t tblAt = frame.at(0x134), countAt = frame.at(0x138);
    g.st32(seAt, g.ld32(cinfo + 0x194u));
    const uint32_t al = g.ld32(cinfo + 0x19Cu);
    g.st32(p1At, 1u << (al & 31u));
    g.st32(m1At, 0xFFFFFFFFu << (al & 31u));
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };

    if (g.ld32(cinfo + 0x114u) != 0 && g.ld32(entropy + 0x34u) == 0) // process_restart
    {
        const uint32_t bitsLeft = g.ld32(entropy + 0x18u);
        const uint32_t reader = g.ld32(cinfo + 0x1B8u);
        g.st32(reader + 0x18u, g.ld32(reader + 0x18u) +
                                    static_cast<uint32_t>(static_cast<int32_t>(bitsLeft) / 8)); // discarded_bytes
        g.st32(entropy + 0x18u, 0u);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, bitsLeft);
        setReg(ctx, 6, lt(0xFFFFFFFFu, bitsLeft) ? 1u : 0u);
        setReg(ctx, 7, reader);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B8u) + 8u), {}); // read_restart_marker
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
        g.st32(entropy + 0x20u, 0u); // EOBRUN
        g.st32(entropy + 0x34u, g.ld32(cinfo + 0x114u));
        if (g.ld32(cinfo + 0x1A0u) == 0)
            g.st32(entropy + 8u, 0u); // insufficient_data
    }

    if (g.ld32(entropy + 8u) == 0)
    {
        g.st32(state + 0x14u, cinfo);
        g.st32(countAt, 0u);
        g.st32(blockAt, g.ld32(mcuData));
        const uint32_t src = g.ld32(cinfo + 0x18u);
        g.st32(state, g.ld32(src));
        g.st32(state + 4u, g.ld32(src + 4u));
        uint32_t k = g.ld32(cinfo + 0x190u); // Ss
        g.st32(tblAt, g.ld32(entropy + 0x48u));
        g.st32(eobAt, g.ld32(entropy + 0x20u));
        uint64_t buffer = g.ld64(entropy + 0x10u);
        uint32_t bits = g.ld32(entropy + 0x18u);

        const auto fill = [&](uint32_t nbits) { // jpeg_fill_bit_buffer(&state, buffer, bits, nbits)
            setReg(ctx, 4, state);
            setReg64(ctx, 5, buffer);
            setReg(ctx, 6, bits);
            setReg(ctx, 7, nbits);
            call(rdram, ctx, runtime, 0x21F860u, {});
            return reg64(ctx, 2) != 0;
        };
        const auto peek = [&](uint32_t shift, uint32_t mask) {
            return static_cast<uint32_t>(static_cast<int64_t>(buffer) >> (shift & 63u)) & mask;
        };
        const auto undo = [&]() {
            while (static_cast<int32_t>(g.ld32(countAt)) > 0)
            {
                const uint32_t n = g.ld32(countAt) - 1u;
                g.st32(countAt, n);
                g.st16(g.ld32(blockAt) + g.ld32(newnz + n * 4u) * 2u, 0u);
            }
            ret(ctx, 0u);
        };
        // one correction bit for a coefficient already non-zero; false when the data ran out
        const auto correct = [&](uint32_t coef) {
            if (static_cast<int32_t>(bits) > 0)
                --bits;
            else
            {
                if (!fill(1u))
                    return false;
                buffer = g.ld64(state + 8u);
                bits = g.ld32(state + 0x10u) - 1u;
            }
            if (peek(bits, 1u) != 0)
            {
                const int16_t v = static_cast<int16_t>(g.ld16(coef));
                if ((static_cast<uint32_t>(static_cast<int32_t>(v)) & g.ld32(p1At)) == 0)
                    g.st16(coef, static_cast<uint16_t>(g.ld16(coef) + (v >= 0 ? g.ld32(p1At) : g.ld32(m1At))));
            }
            return true;
        };
        const auto coefAt = [&](uint32_t kk) { return g.ld32(blockAt) + g.ld32(kNaturalOrder + kk * 4u) * 2u; };

        if (g.ld32(eobAt) == 0)
        {
            while (!lt(g.ld32(seAt), k))
            {
                // HUFF_DECODE
                uint32_t sym;
                bool slow = false;
                if (lt(bits, 8u))
                {
                    if (!fill(0u))
                        return undo();
                    bits = g.ld32(state + 0x10u);
                    buffer = g.ld64(state + 8u);
                    if (lt(bits, 8u))
                    {
                        setReg(ctx, 8, 1u);
                        slow = true;
                    }
                }
                if (!slow)
                {
                    const uint32_t look = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int64_t>(buffer) >> ((bits - 8u) & 63u))) & 0xFFu;
                    const uint32_t tbl = g.ld32(tblAt);
                    const uint32_t nb = g.ld32(tbl + 0x11Cu + look * 4u);
                    setReg(ctx, 8, nb != 0 ? nb : 9u);
                    if (nb != 0)
                    {
                        bits -= nb;
                        sym = g.ld8(tbl + 0x51Cu + look);
                    }
                    else
                        slow = true;
                }
                if (slow)
                {
                    setReg(ctx, 4, state);
                    setReg64(ctx, 5, buffer);
                    setReg(ctx, 6, bits);
                    setReg(ctx, 7, g.ld32(tblAt));
                    call(rdram, ctx, runtime, 0x21E6D0u, {}); // jpeg_huff_decode
                    sym = static_cast<uint32_t>(reg64(ctx, 2));
                    buffer = g.ld64(state + 8u);
                    if (static_cast<int32_t>(sym) < 0)
                        return undo();
                    bits = g.ld32(state + 0x10u);
                }
                int32_t r = static_cast<int32_t>(sym) >> 4;
                uint32_t s = sym & 0xFu;
                bool endOfBand = false;
                if (s != 0)
                {
                    if (s != 1u)
                    {
                        const uint32_t e = g.ld32(cinfo);
                        g.st32(e + 0x14u, 0x76u); // WARNMS(cinfo, JWRN_HUFF_BAD_CODE)
                        setReg64(ctx, 4, cinfo64);
                        setReg(ctx, 5, 0xFFFFFFFFu);
                        setReg(ctx, 6, e);
                        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {});
                    }
                    if (static_cast<int32_t>(bits) > 0)
                        --bits;
                    else
                    {
                        if (!fill(1u))
                            return undo();
                        buffer = g.ld64(state + 8u);
                        bits = g.ld32(state + 0x10u) - 1u;
                    }
                    s = peek(bits, 1u) != 0 ? g.ld32(p1At) : g.ld32(m1At);
                }
                else if (r != 15)
                {
                    const uint32_t run = 1u << (static_cast<uint32_t>(r) & 31u);
                    g.st32(eobAt, run);
                    if (r != 0)
                    {
                        if (lt(bits, static_cast<uint32_t>(r)))
                        {
                            if (!fill(static_cast<uint32_t>(r)))
                                return undo();
                            buffer = g.ld64(state + 8u);
                            bits = g.ld32(state + 0x10u);
                        }
                        bits -= static_cast<uint32_t>(r);
                        const uint32_t more = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int64_t>(buffer) >> (bits & 63u))) &
                                              (g.ld32(eobAt) - 1u);
                        g.st32(eobAt, g.ld32(eobAt) + more);
                    }
                    endOfBand = true;
                }
                if (endOfBand)
                    break;
                // skip r zero coefficients (correcting the non-zero ones on the way)
                do
                {
                    const uint32_t coef = coefAt(k);
                    if (g.ld16(coef) != 0)
                    {
                        if (!correct(coef))
                            return undo();
                    }
                    else if (--r < 0)
                        break;
                    ++k;
                } while (!lt(g.ld32(seAt), k));
                if (s != 0)
                {
                    const uint32_t pos = g.ld32(kNaturalOrder + k * 4u);
                    const uint32_t n = g.ld32(countAt);
                    g.st32(countAt, n + 1u);
                    g.st16(g.ld32(blockAt) + pos * 2u, static_cast<uint16_t>(s));
                    g.st32(newnz + n * 4u, pos);
                }
                ++k;
            }
        }
        if (g.ld32(eobAt) != 0)
        {
            for (; !lt(g.ld32(seAt), k); ++k)
            {
                const uint32_t coef = coefAt(k);
                if (g.ld16(coef) != 0 && !correct(coef))
                    return undo();
            }
            g.st32(eobAt, g.ld32(eobAt) - 1u);
        }
        const uint32_t src2 = g.ld32(cinfo + 0x18u);
        g.st32(src2, g.ld32(state));
        g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(state + 4u));
        g.st64(entropy + 0x10u, buffer);
        g.st32(entropy + 0x18u, bits);
        g.st32(entropy + 0x20u, g.ld32(eobAt));
    }
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
