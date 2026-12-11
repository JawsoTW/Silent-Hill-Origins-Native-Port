// 0x20BCA0 DecodeMcuDcFirst(cinfo, mcuData): libjpeg jdphuff decode_mcu_DC_first. With restarts on and none left
// to go, process_restart first (as in 0x20C340). Unless the data ran short before, decodes each MCU block's DC
// difference with the component's DC table (HUFF_DECODE inline: 8-bit lookahead through look_nbits +0x11C /
// look_sym +0x51C, else jpeg_huff_decode 0x21E6D0; refills by jpeg_fill_bit_buffer 0x21F860), extends it
// (tables 0x6A3FA0 / 0x6A3FE0), adds the component's last DC value and stores it << Al in the block. Returns 1,
// or 0 when the restart marker or the bits ran out.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20BCA0, DecodeMcuDcFirst, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{16, 0xD0}, {17, 0xC0}, {18, 0xB0}, {19, 0xA0}, {20, 0x90},
                             {21, 0x80}, {22, 0x70}, {23, 0x60}, {30, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu), al = g.ld32(cinfo + 0x19Cu);
    const uint32_t extendTest = 0x6A3FA0u, extendOffset = 0x6A3FE0u;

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
        // bitread_working_state on the stack: next byte, bytes left, (get buffer +8, bits left +0x10), cinfo
        const uint32_t br = frame.at(0), state = frame.at(0x20);
        g.st32(br + 0x14u, cinfo);
        const uint32_t src = g.ld32(cinfo + 0x18u);
        g.st32(br, g.ld32(src));
        g.st32(br + 4u, g.ld32(src + 4u));
        uint64_t get = g.ld64(entropy + 0x10u);
        int32_t bits = static_cast<int32_t>(g.ld32(entropy + 0x18u));
        setReg64(ctx, 9, get); // t1 holds the get buffer
        g.stu64(state, g.ldu64(entropy + 0x20u)); // saved: EOBRUN, last_dc_val[4]
        g.stu64(state + 8u, g.ldu64(entropy + 0x28u));
        g.st32(state + 0x10u, g.ld32(entropy + 0x30u));
        const auto fill = [&](uint32_t need) {
            setReg(ctx, 4, br);
            setReg64(ctx, 5, get);
            setReg(ctx, 6, static_cast<uint32_t>(bits));
            setReg(ctx, 7, need);
            call(rdram, ctx, runtime, 0x21F860u, {}); // jpeg_fill_bit_buffer
            const bool ok = reg64(ctx, 2) != 0;
            bits = static_cast<int32_t>(g.ld32(br + 0x10u));
            get = g.ld64(br + 8u);
            setReg64(ctx, 9, get);
            return ok;
        };

        for (int32_t blkn = 0; blkn < static_cast<int32_t>(g.ld32(cinfo + 0x164u)); ++blkn)
        {
            const uint32_t block = g.ld32(mcuData + static_cast<uint32_t>(blkn) * 4u);
            const uint32_t ci = g.ld32(cinfo + 0x168u + static_cast<uint32_t>(blkn) * 4u);
            const uint32_t comp = g.ld32(cinfo + 0x14Cu + ci * 4u);
            const uint32_t tbl = g.ld32(entropy + 0x38u + (g.ld32(comp + 0x14u) << 2));

            // HUFF_DECODE
            int64_t s;
            bool slow = false;
            uint32_t nb = 0;
            if (bits < 8)
            {
                if (!fill(0))
                    return ret(ctx, 0u);
                if (bits < 8)
                {
                    slow = true;
                    nb = 1;
                    setReg(ctx, 8, nb);
                }
            }
            if (!slow)
            {
                const uint32_t look = static_cast<uint32_t>(get >> ((static_cast<uint32_t>(bits) - 8u) & 63u)) & 0xFFu;
                nb = g.ld32(tbl + 0x11Cu + look * 4u);
                setReg(ctx, 8, nb);
                if (nb != 0)
                {
                    bits -= static_cast<int32_t>(nb);
                    s = g.ld8(tbl + 0x51Cu + look);
                }
                else
                {
                    slow = true;
                    nb = 9;
                    setReg(ctx, 8, nb);
                }
            }
            if (slow)
            {
                setReg(ctx, 4, br);
                setReg64(ctx, 5, get);
                setReg(ctx, 6, static_cast<uint32_t>(bits));
                setReg(ctx, 7, tbl);
                setReg64(ctx, 9, get);
                call(rdram, ctx, runtime, 0x21E6D0u, {}); // jpeg_huff_decode(br, get, bits, tbl, nb)
                s = static_cast<int64_t>(reg64(ctx, 2));
                get = g.ld64(br + 8u);
                setReg64(ctx, 9, get);
                // PS2RECOMP-QUIRK: bltz on the 64-bit symbol looks at its low 32 bits
                if (static_cast<int32_t>(s) < 0)
                    return ret(ctx, 0u);
                bits = static_cast<int32_t>(g.ld32(br + 0x10u));
            }

            uint32_t diff = static_cast<uint32_t>(s);
            if (s != 0)
            {
                const int32_t n = static_cast<int32_t>(s);
                if (static_cast<int64_t>(bits) < s)
                {
                    if (!fill(static_cast<uint32_t>(s)))
                        return ret(ctx, 0u);
                }
                setReg(ctx, 8, static_cast<uint32_t>(s) << 2);
                bits -= n;
                const uint32_t r = static_cast<uint32_t>(get >> (static_cast<uint32_t>(bits) & 63u)) &
                                   ((1u << (static_cast<uint32_t>(s) & 31u)) - 1u);
                diff = r;
                const uint32_t k = static_cast<uint32_t>(s) << 2;
                if (static_cast<int32_t>(r) < static_cast<int32_t>(g.ld32(extendTest + k)))
                    diff = r + g.ld32(extendOffset + k); // HUFF_EXTEND
            }
            const uint32_t last = state + 4u + ci * 4u;
            const uint32_t dc = diff + g.ld32(last);
            g.st32(last, dc);
            g.st16(block, static_cast<uint16_t>(dc << (al & 31u)));
        }
        g.st32(g.ld32(cinfo + 0x18u), g.ld32(br));
        g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(br + 4u));
        g.st64(entropy + 0x10u, get);
        g.st32(entropy + 0x18u, static_cast<uint32_t>(bits));
        g.stu64(entropy + 0x20u, g.ldu64(state));
        g.stu64(entropy + 0x28u, g.ldu64(state + 8u));
        g.st32(entropy + 0x30u, g.ld32(state + 0x10u));
    }
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
