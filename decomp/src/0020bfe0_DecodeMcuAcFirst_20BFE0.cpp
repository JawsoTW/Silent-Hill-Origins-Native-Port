// 0x20BFE0 DecodeMcuAcFirst(cinfo, mcuData): libjpeg jdphuff decode_mcu_AC_first. With restarts on and none left
// to go, process_restart first (as in 0x20BCA0). Unless the data ran short before, either counts down a pending
// EOB run, or decodes the block's AC coefficients Ss..Se with the scan's AC table (HUFF_DECODE inline: 8-bit
// lookahead through look_nbits +0x11C / look_sym +0x51C, else jpeg_huff_decode 0x21E6D0; refills by
// jpeg_fill_bit_buffer 0x21F860): each symbol is a zero run r and a size s; s != 0 reads and extends a value
// (tables 0x6A3FA0 / 0x6A3FE0) and stores it << Al at jpeg_natural_order (0x6A56B8) [k]; s == 0 with r == 15
// skips 16, else starts an EOB run of (1 << r) - 1 plus r more bits. Returns 1, or 0 when the restart marker or
// the bits ran out.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20BFE0, DecodeMcuAcFirst, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const int saves[9][2] = {{16, 0xC0}, {20, 0x80}, {17, 0xB0}, {18, 0xA0}, {19, 0x90},
                             {21, 0x70}, {22, 0x60}, {23, 0x50}, {30, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    const int32_t se = static_cast<int32_t>(g.ld32(cinfo + 0x194u));
    const uint32_t al = g.ld32(cinfo + 0x19Cu);
    const uint32_t br = frame.at(0);
    g.st32(br + 0x20u, al);
    const uint32_t extendTest = 0x6A3FA0u, extendOffset = 0x6A3FE0u, naturalOrder = 0x6A56B8u;

    if (g.ld32(cinfo + 0x114u) != 0 && g.ld32(entropy + 0x34u) == 0)
    {
        // process_restart
        const int32_t bitsLeft = static_cast<int32_t>(g.ld32(entropy + 0x18u));
        const uint32_t marker = g.ld32(cinfo + 0x1B8u);
        g.st32(marker + 0x18u, g.ld32(marker + 0x18u) + static_cast<uint32_t>((bitsLeft < 0 ? bitsLeft + 7 : bitsLeft) >> 3));
        g.st32(entropy + 0x18u, 0u);
        setReg(ctx, 5, -1 < bitsLeft ? 1u : 0u);
        setReg(ctx, 6, static_cast<uint32_t>(bitsLeft));
        setReg(ctx, 7, marker);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B8u) + 8u), {}); // read_restart_marker(cinfo)
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
        g.st32(entropy + 0x20u, 0u); // EOBRUN
        g.st32(entropy + 0x34u, g.ld32(cinfo + 0x114u));
        if (g.ld32(cinfo + 0x1A0u) == 0) // unread_marker
            g.st32(entropy + 8u, 0u);    // insufficient_data
    }

    if (g.ld32(entropy + 8u) == 0)
    {
        uint32_t eobrun = g.ld32(entropy + 0x20u);
        if (eobrun != 0)
            --eobrun; // still in an EOB run: nothing to decode for this block
        else
        {
            // bitread_working_state on the stack: next byte, bytes left, (get buffer +8, bits left +0x10), cinfo
            g.st32(br + 0x14u, cinfo);
            const uint32_t src = g.ld32(cinfo + 0x18u);
            const uint32_t block = g.ld32(mcuData);
            int32_t k = static_cast<int32_t>(g.ld32(cinfo + 0x190u)); // Ss
            g.st32(br + 0x24u, block);
            g.st32(br, g.ld32(src));
            g.st32(br + 4u, g.ld32(src + 4u));
            const uint32_t tbl = g.ld32(entropy + 0x48u); // ac_derived_tbl
            uint64_t get = g.ld64(entropy + 0x10u);
            int32_t bits = static_cast<int32_t>(g.ld32(entropy + 0x18u));
            const auto fill = [&](uint32_t need) {
                setReg(ctx, 4, br);
                setReg64(ctx, 5, get);
                setReg(ctx, 6, static_cast<uint32_t>(bits));
                setReg(ctx, 7, need);
                call(rdram, ctx, runtime, 0x21F860u, {}); // jpeg_fill_bit_buffer
                const bool ok = reg64(ctx, 2) != 0;
                get = g.ld64(br + 8u);
                bits = static_cast<int32_t>(g.ld32(br + 0x10u));
                return ok;
            };
            const auto peek = [&](uint32_t n) { // GET_BITS after bits -= n
                return static_cast<uint32_t>(static_cast<int64_t>(get) >> (static_cast<uint32_t>(bits) & 63u)) &
                       ((1u << (n & 31u)) - 1u);
            };

            for (; k <= se; ++k)
            {
                // HUFF_DECODE
                uint32_t sym = 0;
                bool slow = false;
                if (bits < 8)
                {
                    if (!fill(0))
                        return ret(ctx, 0u);
                    if (bits < 8)
                    {
                        slow = true;
                        setReg(ctx, 8, 1u);
                    }
                }
                if (!slow)
                {
                    const uint32_t look =
                        static_cast<uint32_t>(static_cast<int64_t>(get) >> ((static_cast<uint32_t>(bits) - 8u) & 63u)) & 0xFFu;
                    const uint32_t nb = g.ld32(tbl + 0x11Cu + look * 4u);
                    setReg(ctx, 8, nb);
                    if (nb != 0)
                    {
                        bits -= static_cast<int32_t>(nb);
                        sym = g.ld8(tbl + 0x51Cu + look);
                    }
                    else
                    {
                        slow = true;
                        setReg(ctx, 8, 9u);
                    }
                }
                if (slow)
                {
                    setReg(ctx, 4, br);
                    setReg64(ctx, 5, get);
                    setReg(ctx, 6, static_cast<uint32_t>(bits));
                    setReg(ctx, 7, tbl);
                    call(rdram, ctx, runtime, 0x21E6D0u, {}); // jpeg_huff_decode(br, get, bits, tbl, nb)
                    sym = static_cast<uint32_t>(reg64(ctx, 2));
                    get = g.ld64(br + 8u);
                    // PS2RECOMP-QUIRK: bltz on the 64-bit symbol looks at its low 32 bits
                    if (static_cast<int32_t>(sym) < 0)
                        return ret(ctx, 0u);
                    bits = static_cast<int32_t>(g.ld32(br + 0x10u));
                }

                const uint32_t r = static_cast<uint32_t>(static_cast<int32_t>(sym) >> 4);
                const uint32_t s = sym & 0xFu;
                if (s != 0)
                {
                    k += static_cast<int32_t>(r);
                    if (bits < static_cast<int32_t>(s) && !fill(s))
                        return ret(ctx, 0u);
                    setReg(ctx, 8, s << 2);
                    bits -= static_cast<int32_t>(s);
                    uint32_t v = peek(s);
                    if (static_cast<int32_t>(v) < static_cast<int32_t>(g.ld32(extendTest + (s << 2))))
                        v += g.ld32(extendOffset + (s << 2)); // HUFF_EXTEND
                    const uint32_t pos = g.ld32(naturalOrder + static_cast<uint32_t>(k) * 4u);
                    g.st16(block + pos * 2u, static_cast<uint16_t>(v << (al & 31u)));
                }
                else
                {
                    k += 15;
                    if (r != 15)
                    {
                        // EOBr: run of 2^r blocks, this one included
                        eobrun = 1u << (r & 31u);
                        if (r != 0)
                        {
                            if (bits < static_cast<int32_t>(r) && !fill(r))
                                return ret(ctx, 0u);
                            bits -= static_cast<int32_t>(r);
                            eobrun += peek(r);
                        }
                        --eobrun;
                        break;
                    }
                }
            }
            g.st32(g.ld32(cinfo + 0x18u), g.ld32(br));
            g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(br + 4u));
            g.st64(entropy + 0x10u, get);
            g.st32(entropy + 0x18u, static_cast<uint32_t>(bits));
        }
        g.st32(entropy + 0x20u, eobrun);
    }
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
